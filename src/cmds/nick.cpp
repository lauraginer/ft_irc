/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:20:51 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/17 20:47:28 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

static bool parserNick(const std::string &nick)
{
	if(nick.empty() || nick.size() > 9) //IRC establece el limite en 9 caracteres
		return(false);
	
	size_t i = 0;
	const std::string schars = "[]\\`_^{|}"; //caracteres especiales que tolera el irc
	while(i < nick.size())
	{
		unsigned char c = static_cast<unsigned char>(nick[i]);
		bool ok = false;
		if(std::isalpha(c) || schars.find(c) != std::string::npos) //solo el primer caracter debe de contener letras o chars especiales
			ok = true;
		if(i > 0)
		{
			if (std::isdigit(c) || c == '-')
				ok = true;
		}
		if(ok == false)
			return(false);
		i++;
	}
	return(true);
}

static std::string lowerNick(std::string nick) //para evitar el mismo nick repetido en mayusculas
{
	size_t i = 0;
	while(i < nick.size())
	{
		nick[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(nick[i])));
		i++;
	}
	return(nick);
}

void Server::handleNick(const Message &msg, Client &client)
{
	if(msg.params.empty())
	{
		sendRPL(client, "431", ":No nickname given");
		return;
	}
	if(!parserNick(msg.params[0]))
	{
		sendRPL(client, "432", msg.params[0] + " :Erroneous nickname");
		return;
	}
	std::map<int, Client>::iterator it = clients.begin();
	const std::string nickToCheck = lowerNick(msg.params[0]);
	while(it != clients.end()) //nickname repetido
	{
		if(it->first != client.getFd() && it->second.getNick() == nickToCheck)
		{
			sendRPL(client, "433", msg.params[0] + " :Nickname is already in use");
			return;
		}
		++it;
	}
	client.setNick(msg.params[0]);
	tryRegister(client); //por si se usa USER antes que NICK
	std::cout << "Client "<< client.getFd() << " has nick: " << client.getNick() << std::endl;
}