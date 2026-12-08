/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:34:32 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/08 20:47:17 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Message.hpp"
#include <cctype>

Message parseMessage(const std::string &line)
{
	if(line.empty())
		return(msg);

	//comando
	size_t start = line.find_first_not_of(" \t\r\n");
	if(start == std::string::npos)
    	return(msg);
	size_t end = line.find(" \t\r\n", start);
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
	
	return(msg);
}

/*Si la línea está vacía, devuelve un Message con command vacío.
Si empieza por :, lee hasta el primer espacio y guárdalo como prefijo; avanza.
Salta los espacios y lee hasta el siguiente espacio: es el comando. Pásalo a mayúsculas (std::toupper con static_cast<unsigned char>).
Repite: salta espacios; si el siguiente carácter es :, el resto de la línea (sin el :) es el último parámetro y terminas; si no, lee hasta el siguiente espacio y se añade a params.*/