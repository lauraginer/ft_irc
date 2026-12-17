/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:20:51 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/17 21:00:45 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::handlePass(const Message &msg, Client &client)
{
	if(msg.params.empty())
	{
		sendRPL(client, "461", "PASS :Not enough parameters");
		client.setPass(false);
		return;
	}
	if(client.getRegistered()) //por si se utiliza PASS despues de haber pasado tras USER
	{
		sendRPL(client, "462", ":You may not reregister");
		return;
	}
	if(msg.params[0] != password)
	{
		sendRPL(client, "464", ":Password incorrect");
		client.setPass(false);
		return;
	}
	client.setPass(true);
	tryRegister(client); //por si se usa USER antes que PASS
}
