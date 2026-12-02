/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:29:22 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/02 14:00:08 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define MESSAGE_HPP
#ifndef MESSAGE_HPP

#include <string>
#include <iostream>
struct Message
{
	std::string	prefix;
	std::stringm command;
	std::vector<std::string> params;
};

//un mensaje IRC puede ser [:prefijo] COMANDO param1 param2 ... [:último parámetro con espacios]

Message &initMessage();
Message parseMessage(const std::string &line, struct Message msg); //para controlar el parser de cmds

#endif