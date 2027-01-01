/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 18:24:08 by lauragm           #+#    #+#             */
/*   Updated: 2027/01/01 17:45:38 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"

Client::Client(): fd(-1), passOk(false), registered(false), shouldDisconnect(false){}

Client::Client(int fd): fd(fd),passOk(false), registered(false), shouldDisconnect(false){}

Client::Client(const Client &other):
	fd(other.fd),
	inputBuffer(other.inputBuffer),
	outputBuffer(other.outputBuffer),
	nick(other.nick),
	username(other.username),
	realname(other.realname),
	passOk(other.passOk),
	registered(other.registered),
	shouldDisconnect(other.shouldDisconnect){}

Client &Client::operator=(const Client &other)
{
	if (this != &other)
	{
		fd = other.fd;
		inputBuffer = other.inputBuffer;
		outputBuffer = other.outputBuffer;
		nick = other.nick;
		username = other.username;
		realname = other.realname;
		passOk = other.passOk;
		registered = other.registered;
		shouldDisconnect = other.shouldDisconnect;
	}
	return(*this);
}

Client::~Client(){}

int Client::getFd() const
{
	return(fd);
}
bool Client::getRegistered() const
{
	return(registered);
}
bool Client::getPassOk() const
{
	return(passOk);
}
bool Client::getShoulDisconnect() const
{
	return(shouldDisconnect);
}
const std::string  &Client::getNick() const
{
	return(nick);
}
const std::string  &Client::getUsername() const
{
	return(username);
}
const std::string  &Client::getRealname() const
{
	return(realname);
}
void Client::setPass(bool flag)
{
	passOk = flag;
	return;
}
void Client::setRegistered(bool flag)
{
	registered = flag;
	return;
}
void Client::setShoulDisconnect(bool flag)
{
	shouldDisconnect = flag;
	return;
}
void Client::setNick(const std::string name)
{
	nick = name;
	return;
}
void Client::setUsername(const std::string name)
{
	username = name;
	return;
}
void Client::setRealname(const std::string name)
{
	realname = name;
	return;
}
void Client::appendToInput(const char *data, size_t len) 
{
	inputBuffer.append(data, len); //append() para añadir al buffer
}
bool Client::extractLine(std::string &line)
{
	size_t pos = inputBuffer.find('\n');
	if(pos == std::string::npos)
		return(false);
	
	line = inputBuffer.substr(0, pos); //linea extraida hasta pos
	inputBuffer.erase(0, pos + 1);
	
	if(!line.empty() && line[line.size() - 1] == '\r')
		line.erase(line.size() - 1); //quitamos ese \r invisible que se queda en el texto y rompe cosas como el nick
	return(true);
}
void Client::appendToOutput(const std::string &msg)
{
	outputBuffer.append(msg);
}
bool Client::hasOutput() const
{
	if(!outputBuffer.empty())
		return(true);
	return(false);
}
const std::string &Client::getOutputBuffer() const //por si acaso
{
	return(outputBuffer);
}
void Client::removeOutputBuffer(size_t n)
{
	outputBuffer.erase(0, n);
}