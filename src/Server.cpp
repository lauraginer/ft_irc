/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 23:20:51 by lauragm           #+#    #+#             */
/*   Updated: 2027/01/01 19:57:17 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include <csignal>

volatile sig_atomic_t g_running = 1;

void handleSignal(int)
{
	g_running = 0;
}
Server::Server(int pt, const std::string &pass): port(pt), password(pass), serverFd(-1){}

Server::~Server()
{
	size_t i = 0;
	while(i < pollFds.size())
	{
		close(pollFds[i].fd);
		i++;
	}
	pollFds.clear(); //clear es un metodo de varios contenedores que elimina todos los elementos y lo deja vacio, esto es opcional
	clients.clear();
}

void Server::initServer()
{
	serverFd = socket(AF_INET, SOCK_STREAM, 0); //crea el socket de escucha (fd)
	//AF_INET hace referencia al protocolo IPv4, SOCK_STREAM hace referencia al protocolo TCP
	if(serverFd == -1)
		throw std::runtime_error("creation of socket failed");

	int opt = 1; //setsockopt() para establecer ajustes
	if(setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
		throw std::runtime_error("setsockopt failed");

	std::memset(&serverAddress, 0, sizeof(serverAddress)); //inicializamos a 0 antes de rellenar la estructura
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(port); //htons convierte el puerto en orden de bytes de red.
	serverAddress.sin_addr.s_addr = INADDR_ANY; 
	//INADDR_ANY se usa cuando no queremos vincular nuestro socket a ninguna IP concreta y en su lugar hacer que escuche todas las IPs disponibles.

	if(bind(serverFd, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1) //vinculamos el socket a la dirección
		throw std::runtime_error("bind the socket failed");

	if(listen(serverFd, SOMAXCONN) == -1) //convierte el socket a uno pasivo hasta que entren conexiones entrantes
		std::runtime_error("waiting for connections failed");

	//SOMAXCONN es el máximo del sistema
	if(fcntl(serverFd, F_SETFL, O_NONBLOCK) == -1) //pone el socket en modo no bloqueante (como dice el subject)
		throw std::runtime_error("non-blocking mode failed");
	//IMPORTANTE: este paso se debe de poner en cada socket de cliente

	//-----HASTA AQUÍ SE CREA EL SOCKET DE ESCUCHA-----
	struct pollfd serverPoll; //poll decide que hacer con los fds. El programa se duerme hasta que alguno tenga actividad (o pase el timeout), y al volver te dice cuáles
	serverPoll.fd = serverFd;
	serverPoll.events = POLLIN; //POLLIN: Hay algo que leer (en el socket de escucha: hay un cliente esperando)
	serverPoll.revents = 0; //lo rellena poll()

	pollFds.push_back(serverPoll); //con poll empieza el "motor" del servidor, aqui realizas una copia de la estructura al vector
}

void Server::runServer()
{
	while(g_running)
	{
		int ready = poll(&pollFds[0], pollFds.size(), -1); //llamada al so, el programa aparece dormido hasta que ocurra algo en los fds
		if(ready == -1) //ready es el numero de elementos de la lista con revents
		{
			if(!g_running)
				break; //para distinguir de un error comun
			throw std::runtime_error("poll failed");
		}
		std::cout << "poll woke up, " << ready << " fds active" << std::endl;

		//monitoreo de la actividad
		size_t i = 0;
		while(i < pollFds.size()) //para comprobar cuales son los fds activos
		{
			if(pollFds[i].fd == serverFd) 
			{
				if(pollFds[i].revents & POLLIN) //compruebas el bit de POLLIN si esta activado
					acceptClient(); //accept
			}
			else
			{
				if(pollFds[i].revents & (POLLERR | POLLHUP | POLLNVAL)) //desconexión o error
				{
					removeClient(i);
					continue;
				}
				if((pollFds[i].revents & POLLIN) && readClient(i)) //mientras haya datos que leer 
					continue; //recv
				if((pollFds[i].revents & POLLOUT) && writeClient(i)) //escribe sin bloquear
					continue; //send
			}
			i++;
		}
	}
}

void Server::acceptClient() //creamos el socket de cliente con accept()
{
	std::cout << "Handling new connection..." << std::endl;
	
	int clientFd = accept(serverFd, NULL, NULL); //aceptamos conexion con el cliente, pasamos NULL porque de momento no necesitamos la IP del cliente
	if(clientFd == -1)
		std::cerr << "Error: The connection with client failed" << std::endl;

	//al hacer accept, la conexión sale de la cola y el bucle infinito de socket desaparece
	if(fcntl(clientFd, F_SETFL, O_NONBLOCK) == -1) //pone el socket en modo no bloqueante (como dice el subject)
	{
		close(clientFd);
		std::cerr << "Error: could not set client non-blocking" << std::endl;
	}
	
	struct pollfd clientPoll; //creamos de nuevo la estructura para que poll la pueda manejar
	clientPoll.fd = clientFd;
	clientPoll.events = POLLIN;
	clientPoll.revents = 0;

	pollFds.push_back(clientPoll);
	clients[clientFd] = Client(clientFd); //asociamos el fd a su cliente correspondiente y creamos el mapa
	
	std::cout << "New client connected: fd " << clientFd << std::endl;
}

bool Server::readClient(size_t index)
{
	std::cout << "Handling data from client..." << std::endl;
	char buffer[512];
	int fd = pollFds[index].fd; //guardamos el fd, ya que despues de erase el fd no existe y puede crashear

	ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0); // -1 para el char nulo
	if(bytes <= 0) //si es -1 es error, si es 0 es desconectado, pero lo trartamos asi por obligacion del subject (prohibido consultar errno tras recv)
	{
		removeClient(index);
		return(true);
	}
	Client &client = clients[fd]; //el & es para modificar el cliente del mapa, no una copia
	client.appendToInput(buffer, bytes);
	std::string line;
	while(client.extractLine(line))
	{
		std::cout << "Received from fd " << fd << ": [" << line << "]" << std::endl;
		Message msg = parseMessage(line);
		if(msg.command.empty())
			continue;
		handleMessage(msg, client);
		if(client.getShoulDisconnect()) //flag de QUIT
		{
			removeClient(index);
			return(true);
		}
	}
	return(false);
}

void Server::sendTo(int fd, const std::string &msg)  //envia el mensaje al buffer de salida y espera a POLLOUT
{
	clients[fd].appendToOutput(msg);
	
	size_t i = 0;
	while(i < pollFds.size())
	{
		if(pollFds[i].fd == fd)
		{
			pollFds[i].events |= POLLOUT; //avisame cuando pueda escribir en este fd
			break;
		}
		i++;
	}
}

bool Server::writeClient(size_t index)
{
	int fd = pollFds[index].fd;
	Client &client = clients[fd];
	
	const std::string &out = client.getOutputBuffer();
	ssize_t sent = send(fd, out.c_str(), out.size(), 0); //out. es un puntero a los bytes a enviar
	if(sent <= 0) //si falla, eliminamos y devuelve true para que pare el bucle
	{
		removeClient(index);
		return(true);
	}
	client.removeOutputBuffer(sent);
	if(!client.hasOutput())
		pollFds[index].events &= ~POLLOUT; //si ya no queda nada pendiente, deja de pedir POLLOUT
	
	return(false); //el cliente sigue activo
}

void Server::removeClient(size_t index)
{
	int fd = pollFds[index].fd;
	removeFromChannels(clients[fd], "Connection closed"); //QUIT
	std::cout << "Client fd " << fd << " disconnected" << std::endl;
	close(fd);
	clients.erase(fd); //sincronizamos el mapa también
	pollFds.erase(pollFds.begin() + index);
}

void Server::handleMessage(const Message &msg, Client &client)
{	
	if(!client.getRegistered() && msg.command != "PASS" && msg.command != "NICK" && msg.command != "USER" && msg.command != "CAP" && msg.command != "PING" && msg.command != "QUIT") 
	{
		sendRPL(client, "451", ":You have not registered");
    	return;
	}
	else if(msg.command == "CAP" || msg.command == "PING") //comandos del Hexchat que envia (ping es por seguridad)
		return;
	else if(msg.command == "PASS")
		handlePass(msg, client);
	else if(msg.command == "NICK")
		handleNick(msg, client);
	else if(msg.command == "USER")
		handleUser(msg, client);
	else if(msg.command == "JOIN")
		handleJoin(msg, client);
	else if(msg.command == "PRIVMSG")
		handlePrivmsg(msg, client);
	else if(msg.command == "PART")
		handlePart(msg, client);
	else if(msg.command == "QUIT")
		handleQuit(client);
	else if(msg.command == "TOPIC")
		handleTopic(msg, client);
	else
	{
		sendRPL(client, "421", msg.command + " :Unknown command");
    	return;
	}

}

void Server::sendRPL(Client &client, const std::string &code, const std::string &text)
{
	std::string target = client.getNick();
	if(target.empty())
		target = "*";
	sendTo(client.getFd(), ":ircserv " + code + " " + target + " " + text + "\r\n");
}
