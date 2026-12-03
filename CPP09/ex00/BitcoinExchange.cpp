/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nanasser <nanasser@student.42abudhabi.ae>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 23:39:25 by nanasser          #+#    #+#             */
/*   Updated: 2026/11/28 23:39:25 by nanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &copy) : database_(copy.database_)
{}

BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
	{
		database_ = other.database_;
	}
	return (*this);
}

BitcoinExchange::~BitcoinExchange()
{}

const char	*BitcoinExchange::missingFormatLineException::what() const throw()
{
	return (RED "Header does not exist in file! -- Add \033[0m\"date | value\"\033[0;31m to the top of the file." RESET);
}

const char	*BitcoinExchange::noDataException::what() const throw()
{
	return (RED "No data found in file. Add at least one with the following Format: \033[0m\"YYYY-MM-DD | PositiveValue\".");
}

const char	*BitcoinExchange::invalidFileException::what() const throw()
{
	return (RED "Couldn't open file! Double-check the spelling or file permissions.");
}

bool	BitcoinExchange::isValidDate(std::string &date) const
{
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return (true);
	for (size_t i = 0; i < 10; ++i)
	{
		if (i == 4 || i == 7)
			continue ;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return (false);
	}

	int year  = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day   = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12 || day < 1)
		return (false);
	
	int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	/* Because we technically have 365.2422 a year, we need to get as close to
	   the leap year as possible, otherwise, days shifts over the centuries */
	bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

	if (isLeap)
		daysInMonth[1] = 29;
	if (day > daysInMonth[month - 1])
		return (false);
	return (true);
}

bool	BitcoinExchange::setValidRate(std::string &value, std::string &date, std::string &buffer)
{
	if (value.empty())
		return (false);
	size_t i = 0;
	if (value[i] == '+' || value[i] == '-')
		i++;

	bool hasDigit = false;
	bool hasDot = false;
	size_t len = value.length();

	for (; i < len; i++)
	{
		if (std::isdigit(static_cast<unsigned char>(value[i])))
			hasDigit = true;
		else if (value[i] == '.' && !hasDot)
			hasDot = true;
		else
			return (false);
	}
	if (!hasDigit)
		return (false);

	char *endPtr = NULL;
	double rate = std::strtod(value.c_str(), &endPtr);
	if (*endPtr != '\0')
	{
		std::cout << RED "Error: bad input => " RESET << buffer << std::endl;
		return false;
	}
	if (rate < 0)
	{
		std::cout << RED "Error: not a positive number." RESET << std::endl;
		return false;
	}
	if (rate > 1000)
	{
		std::cout << RED "Error: too large a number." RESET << std::endl;
		return false;
	}
	database_[date] = rate;
	return (true);
}

void	BitcoinExchange::parseData(std::ifstream &DBFile)
{
	if (DBFile.is_open() == 0)
		throw invalidFileException();

	std::string	buffer;
	std::getline(DBFile, buffer); // skips first line
	if (buffer != "date | value")
		throw missingFormatLineException();

	while (std::getline(DBFile, buffer))
	{
		size_t pipePos = buffer.find(" | ");
		if (pipePos == std::string::npos)
		{
			std::cerr << RED "Error: bad input => " RESET << buffer << std::endl;
			continue ;
		}

		std::string date = buffer.substr(0, pipePos);
		std::string value = buffer.substr(pipePos + 3);

		if (date.empty() || value.empty() || value.find('|') != std::string::npos
			|| value[0] == ' ' || value[0] == '\t')
		{
			std::cerr << RED "Error: bad input => " RESET << buffer << std::endl;
			continue ;
		}
		if (this->isValidDate(value) == false)
		{
			std::cerr << RED "Error: bad input => " RESET << buffer << std::endl;
			continue ;
		}
		if (!this->setValidRate(value, date, buffer))
			continue ;
		std::cout << date << " => " << database_[date] << std::endl;
	}
	if (database_.empty())
		throw noDataException();
}