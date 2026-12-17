/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:20:51 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/17 21:12:00 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::tryRegister(Client &client)
{
	if(client.getRegistered())
		return;
	if(!client.getPassOk() || client.getNick().empty() || client.getUsername().empty())
		return;
	
	client.setRegistered(true);
	sendRPL(client, "001", ":Welcome to the IRC network, " + client.getNick());
	return;
}

void Server::handleUser(const Message &msg, Client &client)
{	
	if(client.getRegistered())
	{
		sendRPL(client, "462", ":You may not reregister");
		return;
	}
	if(msg.params.size() < 4)
	{
		sendRPL(client, "461", "USER :Not enough parameters");
		return; 
	}
	client.setUsername(msg.params[0]);
	client.setRealname(msg.params[3]);
	tryRegister(client);
	return;
}