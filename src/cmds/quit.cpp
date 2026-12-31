/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quit.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 18:47:46 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/31 14:50:10 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::removeFromChannels(Client &client, const std::string reason)
{
	std::string line = ":" + client.getNick() + "!" + client.getUsername() + "@localhost QUIT :" reason + "\r\n";
	
	std::map<std::string, Channel>::iterator it = channels.begin();
	while(it != channels.end())
	{
		
	}
}

void Server::handleQuit(Client &client)
{
	client.setShoulDisconnect(true);
	return;
}