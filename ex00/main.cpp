/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:52:57 by yesoytur          #+#    #+#             */
/*   Updated: 2026/12/02 19:52:58 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <iostream>

int main(int argc, char **argv)
{
	BitcoinExchange	btc;

	if (argc != 2)
	{
		std::cout << "Error: could not open file." << std::endl;
		return 1;
	}
	if (!btc.loadDatabase("data.csv"))
	{
		std::cout << "Error: could not load database." << std::endl;
		return 1;
	}
	if (!btc.processInput(argv[1]))
		return 1;
	return 0;
}
