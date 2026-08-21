/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Account.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kong <kong@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 17:10:07 by kong              #+#    #+#             */
/*   Updated: 2026/07/30 23:24:26 by kong             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Account.hpp"
#include <iostream>
#include <ctime>

// static member definitions
int		Account::_nbAccounts = 0;
int		Account::_totalAmount = 0;
int		Account::_totalNbDeposits = 0;
int		Account::_totalNbWithdrawals = 0;

// static accessors
int		Account::getNbAccounts( void ) { return _nbAccounts; }
int		Account::getTotalAmount( void ) { return _totalAmount; }
int		Account::getNbDeposits( void ) { return _totalNbDeposits; }
int		Account::getNbWithdrawals( void ) { return _totalNbWithdrawals; }
void	Account::displayAccountsInfos( void )
{
	// account info: [19920104_091532] accounts:8;total:20049;deposits:0;withdrawals:0
	_displayTimestamp();
	std::cout 
		<< "accounts:" << _nbAccounts
		<< ";total:" << _totalAmount
		<< ";deposits:" << _totalNbDeposits
		<< ";withdrawals:" << _totalNbWithdrawals << std::endl;
}

// ctor
Account::Account(int initial_deposit)
{
	_accountIndex = _nbAccounts;
	_amount = initial_deposit;
	_nbDeposits = 0;
	_nbWithdrawals = 0;

	_nbAccounts += 1;
	_totalAmount += initial_deposit;

	// log format: [19920104_091532] index:0;amount:42;created
	_displayTimestamp();
	std::cout 
		<< "index:" << _accountIndex
		<< ";amount:" << _amount
		<< ";created" << std::endl;
}

// destructor
Account::~Account()
{
	_displayTimestamp();
	std::cout 
		<< "index:" << _accountIndex
		<< ";amount:" << _amount
		<< ";closed" << std::endl;
}

// public methods
void	Account::makeDeposit( int deposit )
{
	// [19920104_091532] index:0;p_amount:42;deposit:5;amount:47;nb_deposits:1
	int	p_amount = _amount;

	// ! need to check if amount is proper integer?
	_displayTimestamp();
	if (deposit <= 0)
	{
		// fail: [19920104_091532] index:0;p_amount:47;withdrawal:refused
		std::cout 
		<< "index:" << _accountIndex
		<< ";p_amount:" << p_amount
		<< ";deposit:refused" << std::endl;
		return ;
	}

	_totalAmount += deposit;
	_totalNbDeposits += 1;
	_amount += deposit;
	_nbDeposits += 1;

	std::cout 
		<< "index:" << _accountIndex
		<< ";p_amount:" << p_amount
		<< ";deposit:" << deposit
		<< ";amount:" << _amount
		<< ";nb_deposits:" << _nbDeposits << std::endl;
}

bool	Account::makeWithdrawal( int withdrawal )
{
	int	p_amount = _amount;

	_displayTimestamp();
	// ! need to check if amount is proper integer?
	if (withdrawal <= 0 || withdrawal > checkAmount())
	{
		// fail: [19920104_091532] index:0;p_amount:47;withdrawal:refused
		std::cout 
		<< "index:" << _accountIndex
		<< ";p_amount:" << p_amount
		<< ";withdrawal:refused" << std::endl;
		return (false);
	}
	// success: [19920104_091532] index:1;p_amount:819;withdrawal:34;amount:785;nb_withdrawals:1
	_totalAmount -= withdrawal;
	_totalNbWithdrawals += 1;
	_amount -= withdrawal;
	_nbWithdrawals += 1;

	std::cout 
		<< "index:" << _accountIndex
		<< ";p_amount:" << p_amount
		<< ";withdrawal:" << withdrawal
		<< ";amount:" << _amount
		<< ";nb_withdrawals:" << _nbWithdrawals << std::endl;
	return (true);	
}

int		Account::checkAmount( void ) const
{
	return _amount;
}

void	Account::displayStatus( void ) const
{
	// display status: [19920104_091532] index:0;amount:42;deposits:0;withdrawals:0
	_displayTimestamp();
	std::cout 
		<< "index:" << _accountIndex
		<< ";amount:" << _amount
		<< ";deposits:" << _nbDeposits
		<< ";withdrawals:" << _nbWithdrawals << std::endl;
}

// private helper
void	Account::_displayTimestamp(void)
{
	time_t	now = std::time(NULL);
	tm		*tm_info = std::localtime(&now);
	char	buf[100];

	std::strftime(buf, sizeof(buf), "%Y%m%d_%H%M%S", tm_info);
	std::cout << "[" << buf << "] ";
}
