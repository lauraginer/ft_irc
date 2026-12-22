/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 20:47:46 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/22 21:52:59 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::printMessage(Channel &channel, Client &client)
{
	const std::set<int> &members = channel.getMembers(); //lista total
	std::set<int>::const_iterator it = members.begin();
	while(it != members.end())
	{
		sendTo(*it,":" + client.getNick() + " JOIN " + channel.getName() + "\r\n");
		sendRPL(client.getNick(), "353", "= " + channel.getName() + " :" + members); //mejor una funcion que identifique con la flag del operador cual es y lo añada con el @
		sendRPL(client, "366", channel.getName() + " :End of /NAMES list");
		it++;
	}
}

void Server::handleJoin(const Message &msg, Client &client)
{
	if(msg.params.empty())
	{
		sendRPL(client, "461", "JOIN :Not enough parameters");
		return;
	}
	const std::string &name = msg.params[0];
	if(name.size() < 2 || name[0] != '#')
	{
		sendRPL(client, "403", name + " :No such channel");
		return;
	}
	
	bool isNew = (channels.find(name) == channels.end()); //channels.end es el iterador que devuelve cuando la clave del mapa NO EXISTE
	if(isNew) //flag para canal y operador
		channels[name] = Channel(name); //si no existe la clave, crealo en el mapa con el canal asignado
	
	Channel &channel = channels[name];
	if(channel.isMember(client.getFd())) //si el cliente ya estaba dentro
		return;
	else
	{
		channel.addMember(client.getFd()); //si no, añadelo
		if(isNew)
			channel.addOperator(client.getFd());
	}
	printMessage(channel, client);
}

//Faltan bastantes mas parametros a codear, entre ellas los privilegios del canal, el baneo, si esta lleno, si la contraseña es incorrecta etc etc