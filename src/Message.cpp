/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:34:32 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/02 23:47:46 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Message.hpp"

Message &initMessage()
{
	struct Message init_msg;
	init_msg.prefix = "0";
	init_msg.command = "0";
	init_msg.params = "0";
	
	return(init_msg);
}
Message parseMessage(const std::string &line, struct Message &msg)
{
	if(line.empty())
		return(msg);

	size_t start = line.find_first_not_of(" \t\r\n");
	if(start == std::string::npos)
    return msg;

	size_t end = line.find_first_of(" \t\r\n", start);
	msg.command = line.substr(start, end - start);
	//convertir a mayuscula 
	return(msg);
}

/*Si la línea está vacía, devuelve un Message con command vacío.
Si empieza por :, lee hasta el primer espacio y guárdalo como prefijo; avanza.
Salta los espacios y lee hasta el siguiente espacio: es el comando. Pásalo a mayúsculas (std::toupper con static_cast<unsigned char>).
Repite: salta espacios; si el siguiente carácter es :, el resto de la línea (sin el :) es el último parámetro y terminas; si no, lee hasta el siguiente espacio y se añade a params.*/