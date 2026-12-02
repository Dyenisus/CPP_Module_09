/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:53:17 by yesoytur          #+#    #+#             */
/*   Updated: 2026/12/02 19:53:18 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

/*
** Ford-Johnson (merge-insertion), Knuth TAOCP vol. 3, 5.3.1.
** Both versions sort a sequence of *indices* into the value array, so equal
** values stay distinguishable and each "small" can be matched to its "large".
**   1. Pair up elements; the larger of each pair goes to `larges`.
**   2. Recursively sort `larges` with the same algorithm.
**   3. Main chain = small partner of the smallest large, then all larges.
**   4. Insert the remaining smalls in Jacobsthal order (3,2, 5,4, 11..6, ...),
**      each by binary search bounded by its own large's position.
**   5. An odd leftover element is b(m+1): it has no large, so it joins the
**      Jacobsthal batch containing index m+1 and is searched over the whole
**      chain at that moment (inserting it last would exceed Knuth's F(n)).
** The two implementations are deliberately separate (subject advice).
*/

/* ------------------------------ std::vector ------------------------------ */

static void insertVector(const std::vector<unsigned int> &vals,
	std::vector<size_t> &chain, size_t item, size_t hi)
{
	size_t	lo = 0;

	while (lo < hi)
	{
		size_t	mid = lo + (hi - lo) / 2;
		if (vals[item] < vals[chain[mid]])
			hi = mid;
		else
			lo = mid + 1;
	}
	chain.insert(chain.begin() + lo, item);
}

static void fordJohnsonVector(const std::vector<unsigned int> &vals,
	std::vector<size_t> &idx)
{
	size_t	n = idx.size();

	if (n < 2)
		return;
	std::vector<size_t>	larges;
	std::vector<size_t>	smallOf(vals.size());
	for (size_t i = 0; i + 1 < n; i += 2)
	{
		size_t	a = idx[i];
		size_t	b = idx[i + 1];
		if (vals[a] < vals[b])
			std::swap(a, b);
		larges.push_back(a);
		smallOf[a] = b;
	}
	fordJohnsonVector(vals, larges);

	std::vector<size_t>	chain;
	chain.push_back(smallOf[larges[0]]);
	chain.insert(chain.end(), larges.begin(), larges.end());

	size_t	m = larges.size();
	size_t	total = m + (n % 2);
	size_t	prev = 1;
	size_t	cur = 3;
	while (prev < total)
	{
		size_t	hi = std::min(cur, total);
		for (size_t j = hi; j > prev; --j)
		{
			if (j > m)
			{
				insertVector(vals, chain, idx[n - 1], chain.size());
				continue;
			}
			size_t	large = larges[j - 1];
			size_t	bound = std::find(chain.begin(), chain.end(), large) - chain.begin();
			insertVector(vals, chain, smallOf[large], bound);
		}
		size_t	next = cur + 2 * prev;
		prev = cur;
		cur = next;
	}
	idx.swap(chain);
}

/* ------------------------------ std::deque ------------------------------- */

static void insertDeque(const std::deque<unsigned int> &vals,
	std::deque<size_t> &chain, size_t item, size_t hi)
{
	size_t	lo = 0;

	while (lo < hi)
	{
		size_t	mid = lo + (hi - lo) / 2;
		if (vals[item] < vals[chain[mid]])
			hi = mid;
		else
			lo = mid + 1;
	}
	chain.insert(chain.begin() + lo, item);
}

static void fordJohnsonDeque(const std::deque<unsigned int> &vals,
	std::deque<size_t> &idx)
{
	size_t	n = idx.size();

	if (n < 2)
		return;
	std::deque<size_t>	larges;
	std::deque<size_t>	smallOf(vals.size());
	for (size_t i = 0; i + 1 < n; i += 2)
	{
		size_t	a = idx[i];
		size_t	b = idx[i + 1];
		if (vals[a] < vals[b])
			std::swap(a, b);
		larges.push_back(a);
		smallOf[a] = b;
	}
	fordJohnsonDeque(vals, larges);

	std::deque<size_t>	chain;
	chain.push_back(smallOf[larges[0]]);
	chain.insert(chain.end(), larges.begin(), larges.end());

	size_t	m = larges.size();
	size_t	total = m + (n % 2);
	size_t	prev = 1;
	size_t	cur = 3;
	while (prev < total)
	{
		size_t	hi = std::min(cur, total);
		for (size_t j = hi; j > prev; --j)
		{
			if (j > m)
			{
				insertDeque(vals, chain, idx[n - 1], chain.size());
				continue;
			}
			size_t	large = larges[j - 1];
			size_t	bound = std::find(chain.begin(), chain.end(), large) - chain.begin();
			insertDeque(vals, chain, smallOf[large], bound);
		}
		size_t	next = cur + 2 * prev;
		prev = cur;
		cur = next;
	}
	idx.swap(chain);
}

/* ------------------------------- PmergeMe -------------------------------- */

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other)
	: _input(other._input), _vecResult(other._vecResult), _deqResult(other._deqResult) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_input = other._input;
		_vecResult = other._vecResult;
		_deqResult = other._deqResult;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

// Accepts one number per argument or several separated by spaces;
// an empty or whitespace-only argument is an error.
// Only digits are allowed (no sign); 0 and values above INT_MAX are rejected.
void PmergeMe::parse(int argc, char **argv)
{
	for (int i = 1; i < argc; ++i)
	{
		std::istringstream	iss(argv[i]);
		std::string			token;
		bool				gotToken = false;

		while (iss >> token)
		{
			gotToken = true;
			if (token.find_first_not_of("0123456789") != std::string::npos
				|| token.size() > 10)
				throw std::runtime_error("Error");
			long	value = std::strtol(token.c_str(), NULL, 10);
			if (value <= 0 || value > INT_MAX)
				throw std::runtime_error("Error");
			_input.push_back(static_cast<unsigned int>(value));
		}
		if (!gotToken)
			throw std::runtime_error("Error");
	}
	if (_input.empty())
		throw std::runtime_error("Error");
}

// Timing covers data management too: copy into the container, sort, rebuild.
double PmergeMe::sortWithVector()
{
	std::clock_t	start = std::clock();

	std::vector<unsigned int>	vals(_input.begin(), _input.end());
	std::vector<size_t>			idx(vals.size());
	for (size_t i = 0; i < idx.size(); ++i)
		idx[i] = i;
	fordJohnsonVector(vals, idx);
	_vecResult.clear();
	for (size_t i = 0; i < idx.size(); ++i)
		_vecResult.push_back(vals[idx[i]]);

	return static_cast<double>(std::clock() - start) * 1000000.0 / CLOCKS_PER_SEC;
}

double PmergeMe::sortWithDeque()
{
	std::clock_t	start = std::clock();

	std::deque<unsigned int>	vals(_input.begin(), _input.end());
	std::deque<size_t>			idx(vals.size());
	for (size_t i = 0; i < idx.size(); ++i)
		idx[i] = i;
	fordJohnsonDeque(vals, idx);
	_deqResult.clear();
	for (size_t i = 0; i < idx.size(); ++i)
		_deqResult.push_back(vals[idx[i]]);

	return static_cast<double>(std::clock() - start) * 1000000.0 / CLOCKS_PER_SEC;
}

void PmergeMe::printSequence(const std::string &label,
	const std::vector<unsigned int> &seq) const
{
	std::cout << label;
	for (size_t i = 0; i < seq.size(); ++i)
		std::cout << " " << seq[i];
	std::cout << std::endl;
}

void PmergeMe::run()
{
	double	vecTime = sortWithVector();
	double	deqTime = sortWithDeque();

	printSequence("Before:", _input);
	printSequence("After: ", _vecResult);
	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << _input.size()
		<< " elements with std::vector : " << vecTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _input.size()
		<< " elements with std::deque  : " << deqTime << " us" << std::endl;
}
