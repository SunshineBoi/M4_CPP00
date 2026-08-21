/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Phonebook.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kong <kong@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 11:12:19 by kong              #+#    #+#             */
/*   Updated: 2026/08/21 10:26:58 by kong             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include "Contact.hpp"

class PhoneBook
{
	private:
		Contact		_contacts[8];
		int			_contact_counts;

		bool		isValidPhone(const std::string &str) const;
		bool		isValidId(const std::string &str, int *pos) const;
		std::string	truncate(const std::string &str) const;

	public:
		PhoneBook();
		// copying ctor
		PhoneBook(const PhoneBook& other);
		// copying assignment
		PhoneBook& operator=(const PhoneBook& other);
		// destructor
		~PhoneBook();
		void	addContact();
		void	printTableHeader() const;
		void	printAllContacts() const;
		void	printContact(int contact_nb) const;
		void	searchContact();
};

#endif