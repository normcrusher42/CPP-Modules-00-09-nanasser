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

int	main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cout << "Argument format: ./btc [file]" << std::endl;
		return (1);
	}
	try
	{
		std::ifstream	DBFile(av[1]);
		BitcoinExchange	BTC;
		BTC.readData(DBFile);
		DBFile.close();
	}
	catch (std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
	}
	return (0);
}