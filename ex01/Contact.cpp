/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Contact.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kong <kong@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 11:45:05 by kong              #+#    #+#             */
/*   Updated: 2026/07/02 14:58:15 by kong             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Contact.hpp"

Contact::Contact() {}

// copy ctor
Contact::Contact(const Contact &other)
	: _first_name(other._first_name), _last_name(other._last_name),
		_nickname(other._nickname), _secret(other._secret),
		_phone_nbr(other._phone_nbr) {}

// copy assignment
Contact &Contact::operator=(const Contact &other)
{
	if (this != &other)
	{
		_first_name = other._first_name;
		_last_name = other._last_name;
		_nickname = other._nickname;
		_secret = other._secret;
		_phone_nbr = other._phone_nbr;
	}
	return (*this);
}

// destructor
Contact::~Contact() {}

void	Contact::setFirstName(const std::string &fname)
{
	_first_name = fname;
}

void	Contact::setLastName(const std::string &lname)
{
	_last_name = lname;
}

void	Contact::setNickname(const std::string &nname)
{
	_nickname = nname;
}

void	Contact::setSecret(const std::string &secret)
{
	_secret = secret;
}

void	Contact::setPhoneNbr(const std::string &phone_nbr)
{
	_phone_nbr = phone_nbr;
}

// getter return by const ref to avoid copying
const std::string	&Contact::getFirstName() const
{
	return _first_name;
}

const std::string	&Contact::getLastName() const
{
	return _last_name;
}

const std::string	&Contact::getNickname() const
{
	return _nickname;
}

const std::string	&Contact::getSecret() const
{
	return _secret;
}

const std::string	&Contact::getPhoneNbr() const
{
	return _phone_nbr;
}
