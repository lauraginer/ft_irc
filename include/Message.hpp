/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:29:22 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/08 20:50:13 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define MESSAGE_HPP
#ifndef MESSAGE_HPP

#include <string>
#include <iostream>
struct Message
{
	std::string	prefix; //quien envía (opcional)
	std::stringm command; //orden principal
	std::vector<std::string> params; //datos restantes
};

//un mensaje IRC puede ser [:prefijo] COMANDO param1 param2 ... [:último parámetro con espacios]

Message parseMessage(const std::string &line); //para controlar el parser de cmds

#endif