/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 23:20:59 by lauragm           #+#    #+#             */
/*   Updated: 2027/01/01 19:57:49 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <vector>
#include <map>
#include <csignal>

#include "Client.hpp"
#include "Message.hpp"
#include "Channel.hpp"

extern volatile sig_atomic_t g_running;
void handleSignal(int);

class Server{

	private:
		int	port;
		std::string password;
		int serverFd;
		sockaddr_in serverAddress; //dirección del socket, IPv4 + port
		std::vector<struct pollfd>	pollFds;
		std::map<int, Client> clients;
		std::map<std::string, Channel> channels;


	public:
		Server(int pt, const std::string &pass);
		~Server();

		void initServer();
		void runServer();
		void acceptClient();
		bool readClient(size_t index);
		void sendTo(int fd, const std::string &msg);
		bool writeClient(size_t index);
		void removeClient(size_t index);
		void handleMessage(const Message &msg, Client &client);
		void sendRPL(Client &client, const std::string &code, const std::string &text);
		//CMDS
		void handlePass(const Message &msg, Client &client);
		void handleNick(const Message &msg, Client &client);
		void handleUser(const Message &msg, Client &client);
		void tryRegister(Client &client);
		void handleJoin(const Message &msg, Client &client);
		void printJoin(Channel &channel, Client &client);
		void namesList(Channel &channel, Client &client);
		void handlePrivmsg(const Message &msg, Client &client);
		void printPrivmsg(Channel &channel, Client &client, const std::string &line);
		void handlePart(const Message &msg, Client &client);
		void printPart(Channel &channel, const std::string &line);
		void handleQuit(Client &client);
		void removeFromChannels(Client &client, const std::string &reason);
		void handleTopic(const Message &msg, Client &client);
		void printTopic(Channel &channel, const std::string &line);
		
};

#endif