/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nanasser <nanasser@student.42abudhabi.ae>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 03:07:02 by nanasser          #+#    #+#             */
/*   Updated: 2026/12/05 03:07:02 by nanasser         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

# include <stack>
# include <list> // switch container adapter
# include <sstream>
# include <iostream>
# include <cctype>
# include <stdexcept>
# include <climits>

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

class RPN
{
	private:
		std::stack<int, std::list<int> > stack_;
		void	applyOperator_(const char &op);
	public:
		RPN();
		RPN(const RPN &copy);
		RPN	&operator=(const RPN &other);
		~RPN();

		void	parseTokens(const std::string &expression);
};


#endif