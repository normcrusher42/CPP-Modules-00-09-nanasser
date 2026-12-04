/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nanasser <nanasser@student.42abudhabi.ae>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 23:39:34 by nanasser          #+#    #+#             */
/*   Updated: 2026/11/28 23:39:34 by nanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <fstream>
# include <sstream>
# include <string>
# include <map>
# include <cstdlib>
# include <algorithm>
# include <cctype>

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

class BitcoinExchange
{
	private:
		std::map<std::string, double> database_;
		bool	isValidDate_(const std::string &date) const;
		bool	isValidRate_(const std::string &value, const std::string &buffer, double &rate) const;
		void	printData_(const std::string &date, const double &rate) const;
	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &copy);
		BitcoinExchange	&operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		void	parseData(std::ifstream	&DBFile);

		class missingFormatLineException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
		class noDataException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
		class invalidFileException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
		class invalidDataException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
};

#endif