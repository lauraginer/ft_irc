/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:34:32 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/12 21:37:40 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Message.hpp"
#include <cctype>

Message parseMessage(const std::string &line)
{
	Message msg;
	if(line.empty())
		return(msg);
	//prefijo (opcional por si existiera)
	size_t start = line.find_first_not_of(" ");
	if(start == std::string::npos)
    	return(msg);
	if(line[start] == ':')
	{
		size_t end = line.find(" ", start);
		if(end == std::string::npos)
			return(msg);
		msg.prefix = line.substr(start + 1, end - start - 1);
		start = end;
	}
	//comando
	start = line.find_first_not_of(" ", start); //busca el primer caracter que no pertenece a un conjunto de caracteres
	if(start == std::string::npos)
    	return(msg);
	size_t end = line.find(" ", start);
	if(end == std::string::npos)
		end = line.size();
	msg.command = line.substr(start, end - start);
	size_t i = 0;
	while(i < msg.command.size())
	{
		msg.command[i] = std::toupper(static_cast<unsigned char>(msg.command[i])); //convertir a mayuscula 
		i++;
	}
	start = end;
	//params
	while(true)
	{
		start = line.find_first_not_of(" ", start);
		if(start == std::string::npos)
    		break;
		if(line[start] == ':') //si empieza por :, es el último params
		{
			msg.params.push_back(line.substr(start + 1));
			break;
		}
		end = line.find(" ", start);
		if(end == std::string::npos)
			end = line.size();
		msg.params.push_back(line.substr(start, end - start));
		start = end;
	} 
	//para comprobar si el parser funciona
	/*std::cout << "prefix: " << msg.prefix << std::endl;
	std::cout << "command: " << msg.command << std::endl;
	size_t e = 0;
	while(e < msg.params.size())
	{
		std::cout << "params: " << msg.params[e] << std::endl;
		e++;
	}*/
	return(msg);
}