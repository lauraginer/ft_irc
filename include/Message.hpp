/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:29:22 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/10 21:28:13 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <string>
#include <vector>
#include <iostream>

struct Message
{
	std::string	prefix; //quien envía (opcional)
	std::string command; //orden principal
	std::vector<std::string> params; //datos restantes
};

//un mensaje IRC puede ser [:prefijo] COMANDO param1 param2 ... [:último parámetro con espacios]

Message parseMessage(const std::string &line); //para controlar el parser de cmds

#endif