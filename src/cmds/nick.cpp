/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:20:51 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/13 20:49:56 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::handleNick(const Message &msg, Client &client)
{
	if(msg.params.empty())
	{
		sendRPL(client, "431", ":No nickname given");
		return;
	}
	size_t i = 0;
	if(!std::isalpha(static_cast<unsigned char>(msg.params[0][i]))) //parseo basico de nicks (primer caracter tiene que ser alpha)
	{
		sendRPL(client, "432", ":Erroneous nickname");
		return;
	}
	if(msg.params[0].size() > 9) //IRC establece el limite en 9 caracteres
	{
		sendRPL(client, "432", ":Erroneous nickname");
		return;
	}
	client.setNick(msg.params[0]);
	std::cout << "Client "<< client.getFd() << "has nick: " << client.getNick() << std::endl;
}

//hay que controlar si un NICK ya existe
//nick incorrecto
//colision de apodos