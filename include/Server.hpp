/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 23:20:59 by lauragm           #+#    #+#             */
/*   Updated: 2026/11/29 18:06:17 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <vector>
#include <map>
#include <csignal>

#include "Client.hpp"

extern volatile sig_atomic_t g_running;
void handleSignal(int);

class Server{

	private:
		int	port;
		std::string password;
		int serverFd;
		sockaddr_in serverAddress; //dirección del socket, IPv4 + port
		std::vector<struct pollfd>	pollFds;
		std::map<int, Client> clients;

		std::string                prefix; //parser
		std::string                command;
		std::vector<std::string>   params;

	public:
		Server(int pt, const std::string &pass);
		~Server();

		void initServer();
		void runServer();
		void acceptClient();
		bool readClient(size_t index);
		void sendTo(int fd, const std::string &msg);
		bool writeClient(size_t index);
		void removeClient(size_t index);

		std::string parseMessage(const std::string &line); //para controlar el parser de cmds

};

#endif