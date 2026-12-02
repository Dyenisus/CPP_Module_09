/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:52:54 by yesoytur          #+#    #+#             */
/*   Updated: 2026/12/02 19:52:55 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <map>
# include <string>

class BitcoinExchange
{
	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		bool	loadDatabase(const std::string &path);
		bool	processInput(const std::string &path) const;

	private:
		std::map<std::string, double>	_rates;

		static bool			isValidDate(const std::string &date);
		static bool			parseNumber(const std::string &str, double &out);
		static std::string	trim(const std::string &str);
		void				processLine(const std::string &line) const;
};

#endif
