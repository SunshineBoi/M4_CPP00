/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Contact.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kong <kong@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 10:59:34 by kong              #+#    #+#             */
/*   Updated: 2026/08/21 10:28:54 by kong             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONTACT_HPP
# define CONTACT_HPP

# include "phonebook.h"

class Contact
{
	private:
		std::string	_first_name, _last_name, _nickname, _secret, _phone_nbr;

	public:
		// default constructor
		Contact();
		// copy ctor
		Contact(const Contact& other);
		// copy assignment
		Contact& operator=(const Contact& other);
		// destructor
		~Contact();

		void		setFirstName(const std::string &fname);
		void		setLastName(const std::string &lname);
		void		setNickname(const std::string &nname);
		void		setSecret(const std::string &secret);
		void		setPhoneNbr(const std::string &phone_nbr);
		// getter dont pass modifiable internal references
		const std::string	&getFirstName() const;
		const std::string	&getLastName() const;
		const std::string	&getNickname() const;
		const std::string	&getSecret() const;
		const std::string	&getPhoneNbr() const;
};
#endif