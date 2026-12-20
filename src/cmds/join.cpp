/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 20:47:46 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/20 20:59:54 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void handleJoin(const Message &msg, Client &client)
{
	if(msg.params.empty())
	{
		sendRPL(client, "461", "JOIN :Not enough parameters");
		return;
	}
	const std::string &name = msg.params[0];
	if(name.size() < 2 || name[0] != "#")
	{
		sendRPL(client, "403", name + " :No such channel");
		return;
	}
}

//Faltan bastantes mas parametros a codear, entre ellas los privilegios del canal, el baneo, si esta lleno, si la contraseña es incorrecta etc etc