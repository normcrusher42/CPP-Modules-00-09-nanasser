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
{
	std::ifstream	file("data.csv");
	std::string		line;

	if (!file.is_open())
		throw invalidFileException();
	
	std::getline(file, line);
	line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
	if (line != "date,exchange_rate")
		throw missingFormatLineException();
	while (std::getline(file, line))
	{
		line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
		if (line.empty())
    		continue ;
		size_t commaPos = line.find(',');
		if (commaPos == std::string::npos)
			throw invalidDataException();
		std::string date = line.substr(0, commaPos);
		std::string value = line.substr(commaPos + 1);

		if (!isValidDate_(date))
			throw invalidDataException();
		
		double rate;
		std::istringstream valss(value);
		if (!(valss >> rate) || !valss.eof() || rate < 0)
			throw invalidDataException();
		database_[date] = rate;
	}

	if (database_.empty())
		throw noDataException();
	file.close();
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &copy) : database_(copy.database_)
{}

BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		database_ = other.database_;
	return (*this);
}

BitcoinExchange::~BitcoinExchange()
{}

const char	*BitcoinExchange::missingFormatLineException::what() const throw()
{
	return (RED "header does not exist in file!" RESET);
}

const char	*BitcoinExchange::noDataException::what() const throw()
{
	return (RED "no data found in file. Add at least one with the following Format: \033[0m\"YYYY-MM-DD | 0-1000\".");
}

const char	*BitcoinExchange::invalidFileException::what() const throw()
{
	return (RED "could not open file." RESET);
}

const char	*BitcoinExchange::invalidDataException::what() const throw()
{
	return (RED "invalid Data found in data.csv! Make sure format is \033[0m\"YYYY-MM-DD,0-1000\"");
}

bool	BitcoinExchange::isValidDate_(const std::string &date) const
{
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return (false);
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

bool	BitcoinExchange::isValidRate_(const std::string &value, const std::string &buffer, double &rate) const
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
		{
			std::cerr << RED "Error: bad input => " RESET << buffer << std::endl;
			return (false);
		}
	}
	if (!hasDigit)
	{
		std::cerr << RED "Error: bad input => " RESET << buffer << std::endl;
		return (false);
	}

	char *endPtr = NULL;
	rate = std::strtod(value.c_str(), &endPtr);
	if (*endPtr != '\0')
	{
		std::cerr << RED "Error: bad input => " RESET << buffer << std::endl;
		return false;
	}
	if (rate < 0)
	{
		std::cerr << RED "Error: not a positive number." RESET << std::endl;
		return false;
	}
	if (rate > 1000)
	{
		std::cerr << RED "Error: too large a number." RESET << std::endl;
		return false;
	}
	return (true);
}

void	BitcoinExchange::printData_(const std::string &date, const double &rate) const
{
	std::map<std::string, double>::const_iterator it = database_.lower_bound(date);

	if (it == database_.end() || it->first != date)
	{
		if (it == database_.begin())
		{
			std::cerr << RED "Error: bad input => " RESET << date << std::endl;
			return ;
		}
		--it;
	}
	std::cout << date << " => " << rate << " = " << (rate * it->second) << std::endl;
}

void	BitcoinExchange::readData(std::ifstream &DBFile)
{
	if (DBFile.is_open() == 0)
		throw invalidFileException();

	bool	isEmpty = true;
	std::string	buffer;
	std::getline(DBFile, buffer); // skips first line
	buffer.erase(std::remove(buffer.begin(), buffer.end(), '\r'), buffer.end());
	if (buffer != "date | value")
		throw missingFormatLineException();

	while (std::getline(DBFile, buffer))
	{
		buffer.erase(std::remove(buffer.begin(), buffer.end(), '\r'), buffer.end());
		if (buffer.empty())
			continue ;
		isEmpty = false;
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
		if (!(this->isValidDate_(date)))
		{
			std::cerr << RED "Error: bad input => " RESET << buffer << std::endl;
			continue ;
		}
		double	rate = 0.0;
		if (!(this->isValidRate_(value, buffer, rate)))
			continue ;
		printData_(date, rate);
	}
	if (isEmpty)
		throw noDataException();
}
