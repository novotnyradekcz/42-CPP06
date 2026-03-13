/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnovotny <rnovotny@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:09:37 by rnovotny          #+#    #+#             */
/*   Updated: 2026/03/13 16:40:46 by rnovotny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <cstdlib>
#include <climits>
#include <cfloat>
#include <cmath>
#include <iomanip>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter &other) { (void)other; }
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other) { (void)other; return *this; }
ScalarConverter::~ScalarConverter() {}

static bool isChar(const std::string &literal)
{
	return literal.length() == 1 && !std::isdigit(literal[0]);
}

static bool isQuotedChar(const std::string &literal)
{
	return literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'';
}

static bool isInt(const std::string &literal)
{
	if (literal.empty())
		return false;
	
	std::size_t i = 0;
	if (literal[i] == '+' || literal[i] == '-')
		i++;
	
	if (i >= literal.length())
		return false;
	
	while (i < literal.length())
	{
		if (!std::isdigit(literal[i]))
			return false;
		i++;
	}
	return true;
}

static bool isFloat(const std::string &literal)
{
	if (literal == "-inff" || literal == "+inff" || literal == "inff" || literal == "nanf")
		return true;
	
	if (literal.empty() || literal[literal.length() - 1] != 'f')
		return false;
	
	std::string num = literal.substr(0, literal.length() - 1);
	std::size_t i = 0;
	bool hasDot = false;
	
	if (num[i] == '+' || num[i] == '-')
		i++;
	
	if (i >= num.length())
		return false;
	
	while (i < num.length())
	{
		if (num[i] == '.')
		{
			if (hasDot)
				return false;
			hasDot = true;
		}
		else if (!std::isdigit(num[i]))
			return false;
		i++;
	}
	return hasDot;
}

static bool isDouble(const std::string &literal)
{
	if (literal == "-inf" || literal == "+inf" || literal == "inf" || literal == "nan")
		return true;
	
	if (literal.empty())
		return false;
	
	size_t i = 0;
	bool hasDot = false;
	
	if (literal[i] == '+' || literal[i] == '-')
		i++;
	
	if (i >= literal.length())
		return false;
	
	while (i < literal.length())
	{
		if (literal[i] == '.')
		{
			if (hasDot)
				return false;
			hasDot = true;
		}
		else if (!std::isdigit(literal[i]))
			return false;
		i++;
	}
	return hasDot;
}

static void printChar(double value)
{
	std::cout << "char: ";
	if (std::isnan(value) || std::isinf(value))
		std::cout << "impossible";
	else if (value < 0 || value > 127)
		std::cout << "impossible";
	else if (value < 32 || value == 127)
		std::cout << "Non displayable";
	else
		std::cout << "'" << static_cast<char>(value) << "'";
	std::cout << std::endl;
}

static void printInt(double value)
{
	std::cout << "int: ";
	if (std::isnan(value) || std::isinf(value))
		std::cout << "impossible";
	else if (value < std::numeric_limits<int>::min() || value > std::numeric_limits<int>::max())
		std::cout << "impossible";
	else
		std::cout << static_cast<int>(value);
	std::cout << std::endl;
}

static void printFloat(double value)
{
	std::cout << "float: ";
	if (std::isnan(value))
		std::cout << "nanf";
	else if (std::isinf(value))
	{
		if (value > 0)
			std::cout << "+inff";
		else
			std::cout << "-inff";
	}
	else
	{
		float f = static_cast<float>(value);
		
		if (std::abs(f) >= 1e6 || (std::abs(f) < 1 && f != 0))
		{
			std::cout << std::scientific << std::setprecision(6) << f << "f";
		}
		else
		{
			std::cout << std::fixed << std::setprecision(1) << f << "f";
		}
	}
	std::cout << std::endl;
}

static void printDouble(double value)
{
	std::cout << "double: ";
	if (std::isnan(value))
		std::cout << "nan";
	else if (std::isinf(value))
	{
		if (value > 0)
			std::cout << "+inf";
		else
			std::cout << "-inf";
	}
	else
	{
		if (std::abs(value) >= 1e15 || (std::abs(value) < 1 && value != 0))
		{
			std::cout << std::scientific << std::setprecision(15) << value;
		}
		else
		{
			std::cout << std::fixed << std::setprecision(1) << value;
		}
	}
	std::cout << std::endl;
}

void ScalarConverter::convert(const std::string &literal)
{
	double value = 0;
	
	if (isChar(literal))
	{
		value = static_cast<double>(literal[0]);
	}	
	else if (isQuotedChar(literal))
	{
		value = static_cast<double>(literal[1]);
	}
	else if (isInt(literal))
	{
		value = static_cast<double>(std::atof(literal.c_str()));
	}
	else if (isFloat(literal))
	{
		if (literal == "nanf")
			value = std::numeric_limits<double>::quiet_NaN();
		else if (literal == "+inff" || literal == "inff")
			value = std::numeric_limits<double>::infinity();
		else if (literal == "-inff")
			value = -std::numeric_limits<double>::infinity();
		else
			value = static_cast<double>(std::atof(literal.c_str()));
	}
	else if (isDouble(literal))
	{
		if (literal == "nan")
			value = std::numeric_limits<double>::quiet_NaN();
		else if (literal == "+inf" || literal == "inf")
			value = std::numeric_limits<double>::infinity();
		else if (literal == "-inf")
			value = -std::numeric_limits<double>::infinity();
		else
			value = std::atof(literal.c_str());
	}
	else
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
		return;
	}
	
	printChar(value);
	printInt(value);
	printFloat(value);
	printDouble(value);
}
