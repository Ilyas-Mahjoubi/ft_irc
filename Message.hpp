/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilmahjou <ilmahjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 04:08:28 by ilmahjou          #+#    #+#             */
/*   Updated: 2026/04/14 04:16:41 by ilmahjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <string>
#include <vector>
#include <iostream>

class Message
{
	private:
		std::string                 _prefix;      // باش نخزنو الـ Prefix إلى كان (غالبا كيبدا بـ :)
		std::string                 _command;     // الأمر الأساسي (بحال NICK, JOIN, PRIVMSG)
		std::vector<std::string>    _parameters;  // المعطيات اللي تابعين للأمر
		std::string                 _rawMessage;  // الميساج الأصلي كامل كيفما وصلنا (مزيانة للـ Debugging)

	public:
		// Orthodox Canonical Form
		Message();
		Message(const Message& obj);
		Message& operator=(const Message& obj);
		~Message();

		// Getters باش نقدرو نقراو المتغيرات من برا
		std::string                 getPrefix() const;
		std::string                 getCommand() const;
		std::vector<std::string>    getParameters() const;
		std::string                 getRawMessage() const;

		// الدالة الأساسية اللي غتقسم لينا السطر
		bool                        parse(const std::string& rawMsg);

		// دالة مساعدة باش نطبعو شنو تقرا (غتعاونك بزاف فـ Debugging)
		void                        printMessage() const;
};

#endif
