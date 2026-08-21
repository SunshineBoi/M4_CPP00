/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kong <kong@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 15:47:02 by kong              #+#    #+#             */
/*   Updated: 2026/08/21 15:34:40 by kong             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Phonebook.hpp"

int main(void)
{
	PhoneBook	phonebook;
	std::string	input;

	while (true)
	{
		std::cout << "Phonebook: Please enter command - ADD, SEARCH, EXIT" << std::endl;
		std::getline(std::cin, input);
		if (std::cin.eof())
			return (0);

		if (input == "ADD")
			phonebook.addContact();
		else if (input == "SEARCH")
			phonebook.searchContact();
		else if (input == "EXIT")
			break ;
	}
	return (0);
}

/*
- class separation		-> Phonebook with contacts
- private fields + accessors	-> encapsulation
- std::getline vs >>	-> input handling edge case
- iomanip (setw, right) -> format table
- OCF form
*/