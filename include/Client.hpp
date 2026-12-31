/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lauragm <lauragm@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 18:24:12 by lauragm           #+#    #+#             */
/*   Updated: 2026/12/31 13:47:04 by lauragm          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>

class Client{
	private:
		int fd;
		std::string inputBuffer;
		std::string outputBuffer; //el buffer de salida que utilizaremos en send()

		std::string nick;
		std::string username;
		std::string realname;
		bool passOk; //ha enviado el PASS bien
		bool registered; //ha completado PASS NICK y USER
		bool shouldDisconnect; // flag de QUIT para desconectar desde server
		
	public:
		Client();
		Client(int fd);
		Client(const Client &other);
		Client &operator=(const Client &other);
		~Client();

		int getFd() const;
		bool getRegistered() const;
		bool getPassOk() const;
		bool getShoulDisconnect() const;
		const std::string &getNick() const;
		const std::string &getUsername() const;
		const std::string &getRealname() const;
		
		void setPass(bool flag);
		void setRegistered(bool flag);
		void setShoulDisconnect(bool flag);
		void setNick(const std::string name);
		void setUsername(const std::string name);
		void setRealname(const std::string name);
		void appendToInput(const char *data, size_t len); 
		bool extractLine(std::string &line);
		void appendToOutput(const std::string &msg);
		bool hasOutput() const;
		const std::string &getOutputBuffer() const;
		void removeOutputBuffer(size_t n);
		
};

#endif