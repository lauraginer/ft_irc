/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:45:38 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/27 14:08:41 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <set>
#include <string>

class Channel{
	private:
		std::string name;
		std::set<int> members;
		std::set<int> operatorwho; //quien es operador (el primero en entrar)

	public:
		Channel();
		Channel(const std::string &nme);
		Channel(const Channel &other);
		Channel &operator=(const Channel &other);
		~Channel();

		const std::string &getName() const;
		void addMember(int fd);
		void removeMember(int fd);
		bool isEmpty() const;
		bool isMember(int fd) const;
		bool isOperator(int fd) const;
		void addOperator(int fd);
		const std::set<int> &getMembers() const;
};

/*set es un tipo de contenedor que guarda elementos sin repetir y ordenados. Es el mejor, ya que un canal no puede tener
 al mismo cliente dos veces, y en caso de borrar es bastante sencillo, es muy parecido al map, pero no guarda clave y valor, solo valores*/
 
#endif