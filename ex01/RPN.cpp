/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:53:05 by yesoytur          #+#    #+#             */
/*   Updated: 2026/12/02 19:53:06 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <limits>
#include <sstream>
#include <stdexcept>

RPN::RPN() {}

RPN::RPN(const RPN &other) : _stack(other._stack) {}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		_stack = other._stack;
	return *this;
}

RPN::~RPN() {}

void RPN::applyOperator(char op)
{
	if (_stack.size() < 2)
		throw std::runtime_error("Error");
	long	right = _stack.top();
	_stack.pop();
	long	left = _stack.top();
	_stack.pop();

	if (wouldOverflow(op, left, right))
		throw std::runtime_error("Error");
	if (op == '+')
		_stack.push(left + right);
	else if (op == '-')
		_stack.push(left - right);
	else if (op == '*')
		_stack.push(left * right);
	else
	{
		if (right == 0)
			throw std::runtime_error("Error");
		_stack.push(left / right);
	}
}

// Signed overflow is undefined behaviour, so it must be detected *before*
// computing: each test rearranges "result > MAX" so nothing overflows itself.
bool RPN::wouldOverflow(char op, long left, long right)
{
	const long	max = std::numeric_limits<long>::max();
	const long	min = std::numeric_limits<long>::min();

	if (op == '+')
		return (right > 0 && left > max - right) || (right < 0 && left < min - right);
	if (op == '-')
		return (right < 0 && left > max + right) || (right > 0 && left < min + right);
	if (op == '*')
	{
		if (left == 0 || right == 0)
			return false;
		if (left > 0)
			return right > 0 ? left > max / right : right < min / left;
		return right > 0 ? left < min / right : left < max / right;
	}
	return left == min && right == -1;
}

// Each token is one character: a digit 0-9 is pushed, an operator pops two
// operands (right first) and pushes the result.
long RPN::evaluate(const std::string &expr)
{
	std::istringstream	iss(expr);
	std::string			token;

	while (!_stack.empty())
		_stack.pop();
	while (iss >> token)
	{
		if (token.size() != 1)
			throw std::runtime_error("Error");
		char	c = token[0];
		if (c >= '0' && c <= '9')
			_stack.push(c - '0');
		else if (c == '+' || c == '-' || c == '*' || c == '/')
			applyOperator(c);
		else
			throw std::runtime_error("Error");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("Error");
	return _stack.top();
}
