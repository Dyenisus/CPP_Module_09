/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:53:09 by yesoytur          #+#    #+#             */
/*   Updated: 2026/12/02 19:53:10 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

# include <list>
# include <stack>
# include <string>

class RPN
{
	public:
		RPN();
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN();

		// Throws std::runtime_error on any invalid expression.
		long	evaluate(const std::string &expr);

	private:
		// std::list as the underlying container: std::stack's default is
		// std::deque, which is kept free for ex02.
		std::stack<long, std::list<long> >	_stack;

		void		applyOperator(char op);
		static bool	wouldOverflow(char op, long left, long right);
};

#endif
