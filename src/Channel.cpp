/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:46:07 by lauragm           #+#    #+#             */
/*   Updated: 2027/01/01 20:29:10 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Channel.hpp"

Channel::Channel(){}

Channel::Channel(const std::string &nme): name(nme){}

Channel::Channel(const Channel &other): name(other.name), members(other.members), operatorwho(other.operatorwho), topic(other.topic){}

Channel &Channel::operator=(const Channel &other)
{
	if (this != &other)
	{
		name = other.name;
		members = other.members;
		operatorwho = other.operatorwho;
		topic = other.topic;
	}
	return(*this);
}
Channel::~Channel(){}

const std::string &Channel::getName() const
{
	return(name);
}
const std::string &Channel::getTopic() const
{
	return(topic);
}
const std::set<int> &Channel::getMembers() const
{
	return(members);
}
void Channel::addMember(int fd)
{
	members.insert(fd);
}
void Channel::removeMember(int fd)
{
	members.erase(fd);
	operatorwho.erase(fd); //si era operador, deja de serlo
}
bool Channel::isMember(int fd) const
{
	return(members.count(fd) > 0); //members.count(fd) devuelve 1 si fd está en el conjunto
}
void Channel::addOperator(int fd)
{
	operatorwho.insert(fd);
}
bool Channel::isOperator(int fd) const
{
	return(operatorwho.count(fd) > 0);
}
bool Channel::isEmpty() const
{
	return(members.empty());
}
void Channel::setTopic(const std::string motive)
{
	topic = motive;
	return;
}
