/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nanasser <nanasser@student.42abudhabi.ae>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 03:11:03 by nanasser          #+#    #+#             */
/*   Updated: 2026/12/06 03:11:03 by nanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <sstream>
# include <string>
# include <vector>
# include <deque>
# include <stdexcept>
# include <cstdlib>
# include <climits>
# include <cctype>
# include <algorithm>
# include <utility>
# include <iomanip>
# include <sys/time.h>

# ifndef GRAY
#  define GRAY "\033[90m"
# endif
# ifndef BWHITE
#  define BWHITE  "\033[1;37m"
# endif
# ifndef RESET
#  define RESET "\033[0m"
# endif
# ifndef RED
#  define RED "\033[0;31m"
# endif
# ifndef BRED
#  define BRED "\033[1;31m"
# endif

class PmergeMe
{
	private:
		std::vector<int>	vec_;
		std::deque<int>		deq_;

		void	sortVector_(std::vector<int> &v);
		void	sortDeque_(std::deque<int> &d);
		template <typename Container>
		void	parseInput_(int ac, char **av, Container &container);
	public:
		PmergeMe();
		PmergeMe(const PmergeMe &copy);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();

		void	run(int ac, char **av);
};

template <typename Container>
void	PmergeMe::parseInput_(int ac, char **av, Container &container)
{
	for (int i = 1; i < ac; ++i)
	{
		std::istringstream iss(av[i]);
		std::string token;
		bool hasToken = false;

		while (iss >> token)
		{
			hasToken = true;
			size_t start = (token[0] == '+' && token.length() > 1) ? 1 : 0;
			for (size_t j = start; j < token.length(); ++j)
			{
				if (!std::isdigit(static_cast<unsigned char>(token[j])))
					throw std::runtime_error("Error");
			}
			long val = std::atol(token.c_str());
			if (token.length() > 11 || val < 0 || val > INT_MAX)
				throw std::runtime_error("Error");

			container.push_back(static_cast<int>(val));
		}
		if (!hasToken)
			throw std::runtime_error("Error");
	}
}

#endif