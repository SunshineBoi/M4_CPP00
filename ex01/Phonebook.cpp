/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Phonebook.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kong <kong@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 11:59:58 by kong              #+#    #+#             */
/*   Updated: 2026/08/21 15:34:17 by kong             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Phonebook.hpp"

bool	PhoneBook::isValidPhone(const std::string &str) const
{
	for (size_t i = 0; i < str.length(); i++)
	{
		// str[i] is of type char, its high bit represent -1 instead of 255.
		// this causes isdigit to throw UB.
		// casting to unsigned char forces zero-extension, so 0xFF becomes 255.
		if (!std::isdigit(static_cast<unsigned char>(str[i])))
		{
			std::cout << "Phonebook: Invalid phone number! Please try again." << std::endl;
			return false;
		}
	}
	return true;
}

bool	PhoneBook::isValidId(const std::string &str, int *pos) const
{
	int		limit;
	int		contact_pos;
	char	*endptr;
	long	val_long;
	int		nok_flag = 0;

	limit = _contact_counts < 8 ? _contact_counts : 8;
	errno = 0;
	// str.c_str() returns char*
	val_long = std::strtol(str.c_str(), &endptr, 10);
	if (*endptr != '\0')  // check if full string is digit
		nok_flag = 1;
	if (errno == ERANGE || val_long > INT_MAX || val_long < INT_MIN) // check errno and range
		nok_flag = 1;
	contact_pos = static_cast<int>(val_long); // explicit narrowing conversion
	if (contact_pos < 1 || contact_pos > limit)
		nok_flag = 1;
	if (nok_flag)
	{
		std::cout << "Phonebook: Please enter numbers between 1 and " << limit << std::endl;
		return (false);
	}
	*pos = contact_pos;
	return (true);
}

PhoneBook::PhoneBook() : _contact_counts(0) {}

// copying ctor
PhoneBook::PhoneBook(const PhoneBook &other)
{
	// copy existing contacts
	for (int i = 0; i < 8; i++)
		_contacts[i] = other._contacts[i];
	_contact_counts = other._contact_counts;
}

// copying assignment
PhoneBook &PhoneBook::operator=(const PhoneBook &other)
{
	if (this != &other)
	{
		for (int i = 0; i < 8; i++)
			_contacts[i] = other._contacts[i];
		_contact_counts = other._contact_counts;
	}
	return *this;
}

// destructor
PhoneBook::~PhoneBook() {}

void	PhoneBook::addContact()
{
	Contact		contact;
	std::string input;

	do {
		std::cout << "Phonebook: Please enter First Name: ";
		std::getline(std::cin, input);
		if (std::cin.eof())
			return ;
	} while (input.empty());
	contact.setFirstName(input);
	do {
		std::cout << "Phonebook: Please enter Last Name: ";
		std::getline(std::cin, input);
		if (std::cin.eof())
			return ;
	} while (input.empty());
	contact.setLastName(input);
	do {
		std::cout << "Phonebook: Please enter Nickname: ";
		std::getline(std::cin, input);
		if (std::cin.eof())
			return ;
	} while (input.empty());
	contact.setNickname(input);
	do {
		std::cout << "Phonebook: Please enter darkest secret: ";
		std::getline(std::cin, input);
		if (std::cin.eof())
			return ;
	} while (input.empty());
	contact.setSecret(input);
	do {
		std::cout << "Phonebook: Please enter Phone Number: ";
		std::getline(std::cin, input);
		if (std::cin.eof())
			return ;
	} while (input.empty() || !isValidPhone(input));
	contact.setPhoneNbr(input);
	_contacts[_contact_counts % 8] = contact;
	_contact_counts += 1;
}

std::string	PhoneBook::truncate(const std::string &str) const
{
	if (str.length() > 10)
		return (str.substr(0, 9) + ".");
	return (str);
}

void	PhoneBook::printTableHeader() const
{
	std::cout << std::right << std::setw(10) << "index";
	std::cout << "|";
	std::cout << std::right << std::setw(10) << "first name";
	std::cout << "|";
	std::cout << std::right << std::setw(10) << "last name";
	std::cout << "|";
	std::cout << std::right << std::setw(10) << "nickname";
	std::cout << std::endl;
}

void	PhoneBook::printAllContacts() const
{
	printTableHeader();
	for (int i = 0; i < _contact_counts && i < 8; i++)
	{
		std::cout << std::right << std::setw(10) << i + 1;
		std::cout << "|";
		std::cout << std::right << std::setw(10) << truncate(_contacts[i].getFirstName());
		std::cout << "|";
		std::cout << std::right << std::setw(10) << truncate(_contacts[i].getLastName());
		std::cout << "|";
		std::cout << std::right << std::setw(10) << truncate(_contacts[i].getNickname());
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

void	PhoneBook::printContact(int contact_pos) const
{	
	const Contact &c = _contacts[contact_pos - 1];
	std::cout << "First Name: " + c.getFirstName() << std::endl;
	std::cout << "Last Name: " + c.getLastName() << std::endl;
	std::cout << "Nickname: " + c.getNickname() << std::endl;
	std::cout << "Phone Number: " + c.getPhoneNbr() << std::endl;
	std::cout << "Darkest Secret: " + c.getSecret() << std::endl;
}

void	PhoneBook::searchContact()
{
	std::string	input_contact_pos;
	int			contact_pos;

	if (_contact_counts == 0)
	{
		std::cout << "Phonebook: Phonebook is empty, nothing to be displayed.." << std::endl;
		return ;
	}
	// print contacts table
	printAllContacts();
	do {
		// prompt for contact id
		std::cout << "Phonebook: Please enter contact index: ";
		std::getline(std::cin, input_contact_pos);
		if (std::cin.eof())
			return ;
	} while (input_contact_pos.empty() || !isValidId(input_contact_pos, &contact_pos));
	printContact(contact_pos);
}
