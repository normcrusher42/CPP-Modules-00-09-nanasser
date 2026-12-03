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
# include <string>
# include <map>
# include <cstdlib>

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
	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &copy);
		BitcoinExchange	&operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		void	parseData(std::ifstream	&DBFile);
		bool	isValidDate(std::string &date) const;
		bool	setValidRate(std::string &rate, std::string &date, std::string &buffer);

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
};

#endif