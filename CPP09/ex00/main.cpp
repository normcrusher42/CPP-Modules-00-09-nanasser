/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nanasser <nanasser@student.42abudhabi.ae>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 23:38:23 by nanasser          #+#    #+#             */
/*   Updated: 2026/11/28 23:38:23 by nanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

void	BitcoinExchange::parse_data(std::ifstream &File)
{
	std::string	buffer;
	std::getline(File, buffer); // skips first line
	while (std::getline(File, buffer))
	{
		size_t commaPos = buffer.find(',');
		if (commaPos == std::string::npos)
			continue ;
		std::string date = buffer.substr(0, commaPos);
		std::string value = buffer.substr(commaPos + 1);
		float rate = static_cast<float>(std::strtod(value.c_str(), NULL));
		database_[date] = rate;
	}
	// for (std::map<std::string, float>::iterator it = database_.begin(); it != database_.end(); ++it)
	// {
	// 	std::cout << it->first << " | " << it->second << std::endl;
	// }
}

int	main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cout << RED "No input file >.< - 1 argument is missing" RESET << std::endl;
		return (1);
	}

	std::ifstream	DBFile(av[1]);
	if (DBFile.is_open() == 0)
	{
		std::cout << RED "Couldn't open file! It might not exist or is locked by permissions" << std::endl;
		return (1);
	}
	BitcoinExchange	BTC;
	BTC.parse_data(DBFile);
	DBFile.close();
	return (0);
}