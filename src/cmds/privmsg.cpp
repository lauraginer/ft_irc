/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   privmsg.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:47:46 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/26 23:42:52 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::printPrivmsg(Channel &channel, Client &client, const std::string &line)
{
	const std::set<int> &members = channel.getMembers(); //lista total
	std::set<int>::const_iterator it = members.begin();
	while(it != members.end())
	{
		if(*it != client.getFd()) //ponemos esto para saltar al emisor
			sendTo(*it, line);
		++it;
	}	
}
void Server::handlePrivmsg(const Message &msg, Client &client)
{
	if(msg.params.empty() || msg.params[0].empty())
	{
		sendRPL(client, "411", ":No recipient given (PRIVMSG)");
		return;
	}
	if(msg.params.size() < 2 || msg.params[1].empty())
	{
		sendRPL(client, "412", ":No text to send");
		return;
	}
	std::string target = msg.params[0];
	std::string text = msg.params[1];
	std::string line = ":" + client.getNick() + "!" + client.getUsername() + "@localhost PRIVMSG " + target + " :" + text + "\r\n";

	if(target[0] == '#') 
	{
		std::map<std::string, Channel>::iterator it = channels.find(target); //si el canal no existe
		if(it == channels.end())
		{
			sendRPL(client, "401", target + " :No such nick/channel");
			return;
		}
		Channel &channel = it->second;
		if(!channel.isMember(client.getFd())) //si el emisor no es miembro del canal
		{
			sendRPL(client, "404", target + " :Cannot send to channel");
			return;
		}
		printPrivmsg(channel, client, line);
	}
	else //si no hay canal(es otro cliente)
	{
		std::map<int, Client>::iterator ct = clients.begin();
		while(ct != clients.end())
		{
			if(ct->second.getNick() == target)
				break;
			++ct;
		}
		if(ct == clients.end())
		{
			sendRPL(client, "401", target + " :No such nick/channel");
			return;
		}
		Client &receptor = ct->second;
		sendTo(receptor.getFd(), line); //enviamos al receptor
	}
}

//NO SE SI ES NORMAL ENVIARTE UN MENSAJE A TI MISMO