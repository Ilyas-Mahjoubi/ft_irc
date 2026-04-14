/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilmahjou <ilmahjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 04:14:38 by ilmahjou          #+#    #+#             */
/*   Updated: 2026/04/14 04:23:52 by ilmahjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Message.hpp"


Message::Message() {}

Message::Message(const Message& obj)
{
	*this = obj;
}

Message& Message::operator=(const Message& obj)
{
	if (this != &obj)
	{
		this->_prefix = obj._prefix;
		this->_command = obj._command;
		this->_parameters = obj._parameters;
		this->_rawMessage = obj._rawMessage;
	}
	return *this;
}

Message::~Message() {}

std::string Message::getPrefix() const
{
	return _prefix;
}
std::string Message::getCommand() const
{
	return _command;
}
std::vector<std::string> Message::getParameters() const
{
	return _parameters;
}
std::string Message::getRawMessage() const
{
	return _rawMessage;
}

bool Message::parse(const std::string& rawMsg)
{
	// 1. نخزنو الميساج الأصلي ونخويو المتغيرات باش يلا استعملنا نفس لوبجي مايتخلطش داكشي
	_rawMessage = rawMsg;
	_prefix.clear();
	_command.clear();
	_parameters.clear();

	std::string msg = rawMsg;

	// 2. نحيدو \r و \n من اللخر ديال السطر يلا كانو
	while (!msg.empty() && (msg[msg.length() - 1] == '\n' || msg[msg.length() - 1] == '\r')) {
		msg.erase(msg.length() - 1);
	}

	// يلا كان الميساج خاوي من بعد ما حيدنا \r\n، نرجعو false
	if (msg.empty()) return false;

	size_t pos = 0;
	size_t spacePos = 0;

	// 3. نقلبو على الـ Prefix (كيبدا بـ ':' وكيكون هو الكلمة الأولى)
	if (msg[pos] == ':') {
		spacePos = msg.find(' ', pos);
		if (spacePos == std::string::npos) return false; // ميساج مامقادش
		// كنهزو داكشي اللي بين ':' و أول espace
		_prefix = msg.substr(1, spacePos - 1);
		pos = spacePos + 1;
	}

	// ننقزو أي مساحات خاوية زايدة (Spaces)
	while (pos < msg.length() && msg[pos] == ' ') pos++;

	// 4. نجبدو الـ Command (الأمر)
	spacePos = msg.find(' ', pos);
	if (spacePos == std::string::npos) {
		// يلا مالقينا حتى espace، كيعني الميساج فيه غير أمر بوحدو بلا معطيات (بحال PING)
		_command = msg.substr(pos);
		return true;
	} else {
		_command = msg.substr(pos, spacePos - pos);
		pos = spacePos + 1;
	}

	// 5. نجبدو الـ Parameters (المعطيات)
	while (pos < msg.length()) {
		// ننقزو المساحات الخاوية بين المعطيات
		while (pos < msg.length() && msg[pos] == ' ') pos++;
		if (pos >= msg.length()) break;

		// * اللقطة المهمة *: يلا لقينا ':' كيعني داكشي اللي بقا كامل كيتعتبر معطى واحد
		if (msg[pos] == ':') {
			_parameters.push_back(msg.substr(pos + 1));
			break; // صافي سالينا، حيت هزينا كولشي اللي بقا
		}

		// يلا مالقيناش ':'، كنهزو غير الكلمة حتى لـ espace الجاي
		spacePos = msg.find(' ', pos);
		if (spacePos == std::string::npos) {
			_parameters.push_back(msg.substr(pos));
			break;
		} else {
			_parameters.push_back(msg.substr(pos, spacePos - pos));
			pos = spacePos + 1;
		}
	}

	return true;
}

// ==========================================
// Helper method for Debugging
// ==========================================

void Message::printMessage() const
{
	std::cout << "--- Parsed Message ---" << std::endl;
	std::cout << "Prefix  : [" << _prefix << "]" << std::endl;
	std::cout << "Command : [" << _command << "]" << std::endl;
	std::cout << "Params  : " << _parameters.size() << std::endl;
	for (size_t i = 0; i < _parameters.size(); ++i)
	{
		std::cout << "  - Param[" << i << "]: [" << _parameters[i] << "]" << std::endl;
	}
	std::cout << "----------------------\n" << std::endl;
}
