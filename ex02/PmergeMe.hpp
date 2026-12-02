/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:53:21 by yesoytur          #+#    #+#             */
/*   Updated: 2026/12/02 19:53:22 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <deque>
# include <string>
# include <vector>

class PmergeMe
{
	public:
		PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();

		// Throws std::runtime_error on invalid input.
		void	parse(int argc, char **argv);
		void	run();

	private:
		std::vector<unsigned int>	_input;
		std::vector<unsigned int>	_vecResult;
		std::deque<unsigned int>	_deqResult;

		double	sortWithVector();
		double	sortWithDeque();
		void	printSequence(const std::string &label,
					const std::vector<unsigned int> &seq) const;
};

#endif
