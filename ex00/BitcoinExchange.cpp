/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:52:50 by yesoytur          #+#    #+#             */
/*   Updated: 2026/12/02 19:52:51 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _rates(other._rates) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_rates = other._rates;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

std::string BitcoinExchange::trim(const std::string &str)
{
	std::string::size_type	start = str.find_first_not_of(" \t\r");
	std::string::size_type	end = str.find_last_not_of(" \t\r");

	if (start == std::string::npos)
		return "";
	return str.substr(start, end - start + 1);
}

// Strict YYYY-MM-DD with real calendar checks (month length, leap years).
bool BitcoinExchange::isValidDate(const std::string &date)
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	for (std::string::size_type i = 0; i < date.size(); ++i)
	{
		if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}
	int	year = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day = std::atoi(date.substr(8, 2).c_str());
	int	daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	if (month < 1 || month > 12 || day < 1)
		return false;
	bool	leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
	if (month == 2 && leap)
		return day <= 29;
	return day <= daysInMonth[month - 1];
}

// Plain decimals only: optional sign, digits, at most one '.', at least one
// digit. strtod alone would also take hex (0x10), exponents (1e2), inf and nan.
bool BitcoinExchange::parseNumber(const std::string &str, double &out)
{
	std::string::size_type	i = 0;
	bool					digit = false;
	bool					dot = false;

	if (i < str.size() && (str[i] == '+' || str[i] == '-'))
		++i;
	for (; i < str.size(); ++i)
	{
		if (std::isdigit(static_cast<unsigned char>(str[i])))
			digit = true;
		else if (str[i] == '.' && !dot)
			dot = true;
		else
			return false;
	}
	if (!digit)
		return false;
	out = std::strtod(str.c_str(), NULL);
	return true;
}

bool BitcoinExchange::loadDatabase(const std::string &path)
{
	std::ifstream	file(path.c_str());
	std::string		line;
	double			rate;

	if (!file.is_open())
		return false;
	std::getline(file, line);
	while (std::getline(file, line))
	{
		std::string::size_type	comma = line.find(',');
		if (comma == std::string::npos)
			continue;
		std::string	date = trim(line.substr(0, comma));
		if (isValidDate(date) && parseNumber(trim(line.substr(comma + 1)), rate))
			_rates[date] = rate;
	}
	return !_rates.empty();
}

void BitcoinExchange::processLine(const std::string &line) const
{
	std::string::size_type	sep = line.find(" | ");
	double					value;

	if (sep == std::string::npos)
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}
	std::string	date = trim(line.substr(0, sep));
	std::string	valueStr = trim(line.substr(sep + 3));
	if (!isValidDate(date) || !parseNumber(valueStr, value))
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}
	if (value < 0)
	{
		std::cout << "Error: not a positive number." << std::endl;
		return;
	}
	if (value > 1000)
	{
		std::cout << "Error: too large a number." << std::endl;
		return;
	}
	// upper_bound = first date strictly after; step back one = closest lower-or-equal date.
	std::map<std::string, double>::const_iterator	it = _rates.upper_bound(date);
	if (it == _rates.begin())
	{
		std::cout << "Error: no data before => " << date << std::endl;
		return;
	}
	--it;
	// Default precision is 6 significant digits, which turns 47115930 into
	// 4.71159e+07; 10 digits covers max value (1000) * any realistic rate.
	double	result = value * it->second;
	if (result == 0.0)
		result = 0.0;	// -0 == 0 is true, so this turns -0 into +0 for printing
	std::cout << date << " => " << valueStr << " = "
		<< std::setprecision(10) << result << std::endl;
}

// A directory "opens" fine on Linux but the first read fails without
// reaching EOF (EISDIR), so peek() catches it; an empty file reaches EOF.
bool BitcoinExchange::processInput(const std::string &path) const
{
	std::ifstream	file(path.c_str());
	std::string		line;

	if (!file.is_open() || (file.peek() == std::char_traits<char>::eof() && !file.eof()))
	{
		std::cout << "Error: could not open file." << std::endl;
		return false;
	}
	// Blank lines are skipped everywhere; the header is skipped only as the
	// first non-blank line.
	while (std::getline(file, line) && trim(line).empty())
		;
	if (!trim(line).empty() && trim(line) != "date | value")
		processLine(line);
	while (std::getline(file, line))
	{
		if (!trim(line).empty())
			processLine(line);
	}
	return true;
}
