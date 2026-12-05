/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nanasser <nanasser@student.42abudhabi.ae>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 03:07:00 by nanasser          #+#    #+#             */
/*   Updated: 2026/12/05 03:07:00 by nanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN()
{}

RPN::RPN(const RPN &copy) : stack_(copy.stack_)
{}

RPN	&RPN::operator=(const RPN &other)
{
	if (this != &other)
		stack_ = other.stack_;
	return (*this);
}

RPN::~RPN()
{}

void RPN::applyOperator_(const char &op)
{
    if (stack_.size() < 2)
        throw std::runtime_error("Error");

    long right = stack_.top();
    stack_.pop();
    long left = stack_.top();
    stack_.pop();

    long result = 0;
	switch (op)
	{
		case '+': result = left + right; break ;
		case '-': result = left - right; break ;
		case '*': result = left * right; break ;
		case '/': right == 0 ? throw std::runtime_error("Error") : result = left / right; break ;
	}
    if (result > INT_MAX || result < INT_MIN)
        throw std::runtime_error("Error");
    stack_.push(static_cast<int>(result));
}

void	RPN::parseTokens(const std::string &expression)
{
	std::istringstream iss(expression);
	std::string token;

	while (iss >> token)
	{
	    if (token.length() != 1)
	        throw std::runtime_error("Error");

	    char c = token[0];
	    if (std::isdigit(static_cast<unsigned char>(c)))
	        stack_.push(c - '0');
	    else if ((c == '+' || c == '-' || c == '*' || c == '/'))
	        applyOperator_(c);
	    else
		{
	        throw std::runtime_error("Error");
		}
	}
	if (stack_.size() != 1)
    	throw std::runtime_error("Error");

	std::cout << stack_.top() << std::endl;
}
