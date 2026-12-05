/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nanasser <nanasser@student.42abudhabi.ae>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 03:07:03 by nanasser          #+#    #+#             */
/*   Updated: 2026/12/05 03:07:03 by nanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

int	main(int ac, char **av)
{
	if (ac < 2)
	{
		std::cout << "Argument format: ./RPN [expressions]" << std::endl;
		std::cout << "It can be in multiple args or in one string" << std::endl;
		return (1);
	}
	std::string expression;
	for (int i = 1; i < ac; ++i)
	{
	    if (i > 1)
	        expression += " ";
	    expression += av[i];
	}
	if (expression.empty())
	{
		std::cerr << "Real funny. Please put in an actual argument" << std::endl;
		return (1);
	}
	try
	{
		RPN	Calculator;
		Calculator.parseTokens(expression);
	}
	catch (std::exception &e)
	{
		std::cerr << RED << e.what() << RESET << std::endl;
		return (1);
	}
	return (0);
}
