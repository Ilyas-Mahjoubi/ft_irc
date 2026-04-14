/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilmahjou <ilmahjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 04:24:03 by ilmahjou          #+#    #+#             */
/*   Updated: 2026/04/14 04:24:26 by ilmahjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Message.hpp"

int main()
{
	Message msg;

	// تيست 1: أمر عادي
	std::cout << "Test 1: NICK command" << std::endl;
	msg.parse("NICK omar\r\n");
	msg.printMessage();

	// تيست 2: أمر فيه معطى طويل (Trailing parameter)
	std::cout << "Test 2: PRIVMSG with trailing" << std::endl;
	msg.parse("PRIVMSG #42 :Salam ca va shab 1337?\r\n");
	msg.printMessage();

	// تيست 3: أمر مع Prefix (كيكون جاي من سيرفر اخر غالبا)
	std::cout << "Test 3: Command with Prefix" << std::endl;
	msg.parse(":server.name 001 omar :Welcome to the IRC Network\r\n");
	msg.printMessage();

	return 0;
}
