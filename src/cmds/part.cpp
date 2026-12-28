/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   part.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 13:23:46 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/28 19:16:14 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::printPart(Channel &channel, const std::string &line)
{
	const std::set<int> &members = channel.getMembers(); //lista total
	std::set<int>::const_iterator it = members.begin();
	while(it != members.end())
	{
		sendTo(*it, line);
		++it;
	}
	return;
}

void Server::handlePart(const Message &msg, Client &client)
{
	if(msg.params.empty())
	{
		sendRPL(client, "461", "PART :Not enough parameters");
		return;
	}
	std::string name = msg.params[0];
	std::map <std::string, Channel>::iterator it = channels.find(name);
	if(it == channels.end())
	{
		sendRPL(client, "403", name + " :No such channel");
		return;
	}
	Channel &channel = it->second; //recordemos que esto es para usar el objeto ch del mapa en sí
	if(!channel.isMember(client.getFd()))
	{
		sendRPL(client, "442", name + " :You're not on that channel");
		return;
	}
	std::string reason; //El segundo paramatero es opcional (el motivo por el cual te vas)
	if(msg.params.size() > 1 && !msg.params[1].empty())
		reason = msg.params[1];
	
	std::string line = ":" + client.getNick() + "!" + client.getUsername() + "@localhost PART " + name;
	if(!reason.empty())
		line = line + " :" + reason;
	line = line + "\r\n";
	
	printPart(channel, line);
	channel.removeMember(client.getFd());
	if(channel.isEmpty())
		channels.erase(it);

}