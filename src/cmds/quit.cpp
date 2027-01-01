/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quit.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:47:46 by lauragm           #+#    #+#             */
/*   Updated: 2027/01/01 19:08:52 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::removeFromChannels(Client &client, const std::string &reason) //SOLO si el cliente esta conectado a un canal
{
	std::string line = ":" + client.getNick() + "!" + client.getUsername() + "@localhost QUIT :" + reason + "\r\n";
	
	std::map<std::string, Channel>::iterator it = channels.begin();
	while(it != channels.end())
	{
		Channel &channel = it->second;
		if(channel.isMember(client.getFd()))
		{
			channel.removeMember(client.getFd());
			
			const std::set<int> &members = channel.getMembers(); //lista total (avisamos a los demas)
			std::set<int>::const_iterator ti = members.begin();
			while(ti != members.end())
			{
				sendTo(*ti, line);
				++ti;
			}
		}
		if(channel.isEmpty())			 
			channels.erase(it++); //avanzamos y borramos a lo que apuntaba anteriormente
		else
			++it;
	}
}

void Server::handleQuit(Client &client)
{
	client.setShoulDisconnect(true);
	return;
}