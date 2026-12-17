#pragma once

#include <iostream>
#include <cstdlib>
#include <sstream>

struct SimplifiedSqrt
{
    int coefficient;
    int radicand;
};

class Equation
{
	public:
		double _a; 
		double _b;
		double _c;
		int _degree;
		int _discriminant;
		int _equal_index;
		Equation();
		~Equation();

		void setDegree(int degree);
		int check_equation(std::string equation);
		void print_reduced_form();
		void getValues(std::string equation);
		void calculate_solution();
		double calculate_discriminant();
};

template<typename K>
K abs(K number)
{
	if (number < 0)
		return number * -1;
	return number;
}

// 1*X^2+9+6/4*X+9