/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nanasser <nanasser@student.42abudhabi.ae>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 03:09:51 by nanasser          #+#    #+#             */
/*   Updated: 2026/12/06 03:09:51 by nanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
{}

PmergeMe::PmergeMe(const PmergeMe &copy) : vec_(copy.vec_), deq_(copy.deq_)
{}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		vec_ = other.vec_;
		deq_ = other.deq_;
	}
	return (*this);
}

PmergeMe::~PmergeMe()
{}

static double	getTimeUs()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000000.0 + tv.tv_usec);
}

void	PmergeMe::sortVector_(std::vector<int> &v)
{
	if (v.size() < 2)
		return ;

	bool hasStraggler = (v.size() % 2 != 0);
	int straggler = 0;
	if (hasStraggler)
		straggler = v.back();
	std::vector<std::pair<int, int> > pairs;
	size_t pairLimit = v.size() - (hasStraggler ? 1 : 0);

	for (size_t i = 0; i < pairLimit; i += 2)
	{
		if (v[i] >= v[i + 1])
			pairs.push_back(std::make_pair(v[i], v[i + 1]));
		else
			pairs.push_back(std::make_pair(v[i + 1], v[i]));
	}
	std::vector<int> mainChain;
	for (size_t i = 0; i < pairs.size(); ++i)
		mainChain.push_back(pairs[i].first);

	sortVector_(mainChain);

	std::vector<int> pend;
	for (size_t i = 0; i < mainChain.size(); ++i)
	{
		for (size_t j = 0; j < pairs.size(); ++j)
		{
			if (pairs[j].first == mainChain[i])
			{
				pend.push_back(pairs[j].second);
				pairs.erase(pairs.begin() + j);
				break ;
			}
		}
	}
	mainChain.insert(mainChain.begin(), pend[0]);
	size_t insertedCount = 1;
	size_t prevJacob = 1;
	size_t currJacob = 3;

	while (prevJacob < pend.size())
	{
		size_t limit = (currJacob < pend.size()) ? currJacob : pend.size();

		for (size_t k = limit; k > prevJacob; --k)
		{
			int val = pend[k - 1];
			size_t boundIdx = (k - 1) + insertedCount;
			std::vector<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.begin() + boundIdx, val);
			mainChain.insert(pos, val);
			insertedCount++;
		}

		// Jacobsthal number: J(n) = J(n-1) + 2 * J(n-2)
		size_t nextJacob = currJacob + 2 * prevJacob;
		prevJacob = currJacob;
		currJacob = nextJacob;
	}
	if (hasStraggler)
	{
		std::vector<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
		mainChain.insert(pos, straggler);
	}
	v = mainChain;
}

void	PmergeMe::sortDeque_(std::deque<int> &d)
{
	if (d.size() < 2)
		return ;

	bool hasStraggler = (d.size() % 2 != 0);
	int straggler = 0;
	if (hasStraggler)
		straggler = d.back();
	std::deque<std::pair<int, int> > pairs;
	size_t pairLimit = d.size() - (hasStraggler ? 1 : 0);

	for (size_t i = 0; i < pairLimit; i += 2)
	{
		if (d[i] >= d[i + 1])
			pairs.push_back(std::make_pair(d[i], d[i + 1]));
		else
			pairs.push_back(std::make_pair(d[i + 1], d[i]));
	}
	std::deque<int> mainChain;
	for (size_t i = 0; i < pairs.size(); ++i)
		mainChain.push_back(pairs[i].first);

	sortDeque_(mainChain);

	std::deque<int> pend;
	for (size_t i = 0; i < mainChain.size(); ++i)
	{
		for (size_t j = 0; j < pairs.size(); ++j)
		{
			if (pairs[j].first == mainChain[i])
			{
				pend.push_back(pairs[j].second);
				pairs.erase(pairs.begin() + j);
				break ;
			}
		}
	}
	mainChain.insert(mainChain.begin(), pend[0]);

	size_t insertedCount = 1;
	size_t prevJacob = 1;
	size_t currJacob = 3;

	while (prevJacob < pend.size())
	{
		size_t limit = (currJacob < pend.size()) ? currJacob : pend.size();

		for (size_t k = limit; k > prevJacob; --k)
		{
			int val = pend[k - 1];
			size_t boundIdx = (k - 1) + insertedCount;
			std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.begin() + boundIdx, val);
			mainChain.insert(pos, val);
			insertedCount++;
		}

		// Jacobsthal number: J(n) = J(n-1) + 2 * J(n-2)
		size_t nextJacob = currJacob + 2 * prevJacob;
		prevJacob = currJacob;
		currJacob = nextJacob;
	}
	if (hasStraggler)
	{
		std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
		mainChain.insert(pos, straggler);
	}
	d = mainChain;
}

void	PmergeMe::run(int ac, char **av)
{
	std::vector<int> unsorted;
	parseInput_(ac, av, unsorted);

	double startVec = getTimeUs();
	parseInput_(ac, av, vec_);
	sortVector_(vec_);
	double timeVec = getTimeUs() - startVec;

	double startDeq = getTimeUs();
	parseInput_(ac, av, deq_);
	sortDeque_(deq_);
	double timeDeq = getTimeUs() - startDeq;

	std::cout << GRAY << "Before:";
	for (size_t i = 0; i < unsorted.size(); ++i)
		std::cout << " " << unsorted[i];
	std::cout << RESET << std::endl;

	std::cout << BWHITE << "After: ";
	for (size_t i = 0; i < vec_.size(); ++i)
		std::cout << " " << vec_[i];
	std::cout << RESET << std::endl;

	std::cout << std::fixed << std::setprecision(2);
	std::cout << "Time to process a range of " << vec_.size()
			  << " elements with std::vector : " << timeVec << " us" << std::endl;
	std::cout << "Time to process a range of " << deq_.size()
			  << " elements with std::deque  : " << timeDeq << " us" << std::endl;
}
