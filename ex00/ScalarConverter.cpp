#include "ScalarConverter.hpp"
#include <sstream>
#include <iostream>
#include <cctype>
#include <cstdlib>
#include <limits>
#include <cctype>
#include <ostream>
#include <iomanip>
#include <cmath>


ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter &other){
	(void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other){
	(void)other;
	return (*this);
}

ScalarConverter::~ScalarConverter(void) {}

enum e_type{
	T_CHAR,
	T_INT,
	T_FLOAT,
	T_DOUBLE,
	T_INVALID
};

static e_type detectType(const std::string &literal){
	if (literal.empty())
		return (T_INVALID);
	if (literal == "nanf" || literal == "+inff" || literal == "-inff")
		return (T_FLOAT);
	if (literal == "nan" || literal == "+inf" || literal == "-inf")
		return (T_DOUBLE);
	if (literal.length() == 1 && !std::isdigit(static_cast<unsigned char>(literal[0])))
		return (T_CHAR);
	size_t i = 0;
	if (literal[0] == '+' || literal[0] == '-')
		i = 1;
	if (i == literal.length())
		return (T_INVALID);
	while (i < literal.length()){
		if (!std::isdigit(static_cast<unsigned char>(literal[i])))
			break;
		i++;
	}
	if (i == literal.length())
		return (T_INT);
	if (literal[i] == '.')
		i++;
	else
		return (T_INVALID);
	if (i == literal.length() || !std::isdigit(static_cast<unsigned char>(literal[i])))
		return (T_INVALID);
	while (i < literal.length()){
		if (!std::isdigit(static_cast<unsigned char>(literal[i])))
			break;
		i++;
	}
	if (i == literal.length())
		return (T_DOUBLE);
	else if (literal[i] == 'f' && i + 1 == literal.length())
		return (T_FLOAT);
	else
		return (T_INVALID);
}

static void printChar(double value){
	std::cout << "char: ";
	if (value != value || value < 0 || value > 127)
		std::cout << "impossible" << std::endl;
	else if (!std::isprint(static_cast<int>(value)))
		std::cout << "Non displayable" << std::endl;
	else
		std::cout << "'" << static_cast<char>(value) << "'" << std::endl;
}

static void printInt(double value){
	std::cout << "int: ";
	if (value != value || value < std::numeric_limits<int>::min() || value > std::numeric_limits<int>::max())
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(value) << std::endl;
}

static void printFloat(double value){
	std::cout << "float: ";
	if (value != value)
		std::cout << "nanf" << std::endl;
	else if (value == std::numeric_limits<float>::infinity())
		std::cout << "+inff" << std::endl;
	else if (value == -std::numeric_limits<float>::infinity())
		std::cout << "-inff" << std::endl;
	else{
		std::ostringstream oss;
		if (value == std::floor(value))
			oss << std::fixed << std::setprecision(1);
		oss << value;
		std::cout << oss.str() << "f" << std::endl;
	}
}

static void printDouble(double value){
	std::cout << "double: ";
	if (value != value)
		std::cout << "nan" << std::endl;
	else if (value == std::numeric_limits<double>::infinity())
		std::cout << "+inf" << std::endl;
	else if (value == -std::numeric_limits<double>::infinity())
		std::cout << "-inf" << std::endl;
	else{
		std::ostringstream oss;
		if (value == std::floor(value))
			oss << std::fixed << std::setprecision(1);
		oss << value;
		std::cout << oss.str() << std::endl;
	}
}

void ScalarConverter::convert(const std::string &literal){
	e_type type = detectType(literal);
	if (type == T_INT){
		long l = std::strtol(literal.c_str(), NULL, 10);
		if (l < std::numeric_limits<int>::min() || l > std::numeric_limits<int>::max())
			type = T_DOUBLE;
	}
	switch (type)
	{
		case T_CHAR:
		{
			char c = literal[0];
			printChar(static_cast<double>(c));
			printInt(static_cast<double>(c));
			printFloat(static_cast<float>(c));
			printDouble(static_cast<double>(c));
			break;
		}
		case T_INT:
		{
			int i = static_cast<int>(std::strtol(literal.c_str(), NULL, 10));
			printChar(static_cast<double>(i));
			printInt(static_cast<double>(i));
			printFloat(static_cast<float>(i));
			printDouble(static_cast<double>(i));
			break;
		}
		case T_FLOAT:
		{
			float f = static_cast<float>(std::strtod(literal.c_str(), NULL));
			printChar(static_cast<double>(f));
			printInt(static_cast<double>(f));
			printFloat(f);
			printDouble(static_cast<double>(f));
			break;
		}
		case T_DOUBLE:
		{
			double d = std::strtod(literal.c_str(), NULL);
			printChar(d);
			printInt(d);
			printFloat(static_cast<float>(d));
			printDouble(d);
			break;
		}
		case T_INVALID:
			std::cout << "Error: Invalid literal" << std::endl;
			break;
	}
}
