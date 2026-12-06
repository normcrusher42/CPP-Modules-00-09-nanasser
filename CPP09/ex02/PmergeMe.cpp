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

	// Recursively sort the winners!
	sortVector_(mainChain);

	// Rebuild pend so pend[i] is the exact loser that was paired with mainChain[i]
	std::vector<int> pend;
	for (size_t i = 0; i < mainChain.size(); ++i)
	{
		for (size_t j = 0; j < pairs.size(); ++j)
		{
			if (pairs[j].first == mainChain[i])
			{
				pend.push_back(pairs[j].second);
				pairs.erase(pairs.begin() + j); // Remove so duplicate winners don't match the same pair twice
				break ;
			}
		}
	}
}

void	PmergeMe::sortDeque_(std::deque<int> &d)
{
	(void)d;
}

void	PmergeMe::run(int ac, char **av)
{
	double startVec = getTimeUs();
	parseInput_(ac, av, vec_);
	std::vector<int> unsorted = vec_;
	sortVector_(vec_);
	double timeVec = getTimeUs() - startVec;

	double startDeq = getTimeUs();
	parseInput_(ac, av, deq_);
	sortDeque_(deq_);
	double timeDeq = getTimeUs() - startDeq;

	std::cout << "Before:";
	for (size_t i = 0; i < unsorted.size(); ++i)
		std::cout << " " << unsorted[i];
	std::cout << std::endl;

	std::cout << "After: ";
	for (size_t i = 0; i < vec_.size(); ++i)
		std::cout << " " << vec_[i];
	std::cout << std::endl;

	std::cout << "Time to process a range of " << vec_.size()
			  << " elements with std::vector : " << timeVec << " us" << std::endl;
	std::cout << "Time to process a range of " << deq_.size()
			  << " elements with std::deque  : " << timeDeq << " us" << std::endl;
}
