/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:20:51 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/13 18:25:14 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::handleUser(const Message &msg, Client &client)
{
	if(msg.params.size() < 4)
	{
		std::cout << "USER :Not enough parameters" << std::endl;
		client.setRegistered(false);
	}
	client.setUsername(msg.params[0]);
	client.setRealname(msg.params[3]);
	client.setRegistered(true);
	
	if(client.getRegistered() == false)
	{
		std::cout << "USER :You may not reregister" << std::endl;
		return;
	}
	return;
}