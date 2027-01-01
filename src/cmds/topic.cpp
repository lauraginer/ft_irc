/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   topic.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 19:55:39 by lauragm           #+#    #+#             */
/*   Updated: 2027/01/01 21:12:23 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::printTopic(Channel &channel, const std::string &line)
{
	const std::set<int> &members = channel.getMembers();
	std::set<int>::const_iterator it = members.begin();
	while(it != members.end())
	{
		sendTo(*it, line);
		++it;
	}
}

void Server::handleTopic(const Message &msg, Client &client)
{
	if(msg.params.empty())
	{
		sendRPL(client, "461", "TOPIC :Not enough parameters");
		return;
	}
	std::string name = msg.params[0];
	std::map<std::string, Channel>::iterator it = channels.find(name);
	if(it == channels.end())
	{
		sendRPL(client, "403", name + " :No such channel");
		return;
	}
	Channel &channel = it->second;
	if(!channel.isMember(client.getFd()))
	{
		sendRPL(client, "442", name + " :You're not on that channel");
		return;
	}

	if(msg.params.size() < 2)
	{
		std::string topic = channel.getTopic();
		if(topic.empty())
			sendRPL(client, "331", name + " :No topic is set");
		else
			sendRPL(client, "332", name + " :" + topic);
		return;
	}
	std::string newTopic = msg.params[1];
	channel.setTopic(newTopic);
	std::string line = ":" + client.getNick() + "!" + client.getUsername() + "@localhost TOPIC " + name + " :" + newTopic + "\r\n";
	printTopic(channel, line);
}
