#include "computorv1.hpp"

double Equation::calculate_discriminant()
{
	std::cout << "Calculating discriminant (b² - 4ac) :" << std::endl;
	std::cout << "Δ  = " << _b << "² " << "- 4 * " << _a << " * " << _c << std::endl;
	_discriminant = (_b * _b) - (4 * _a * _c);
	std::cout << "Δ  = " << _discriminant << std::endl;
	return (_discriminant); 
}

int gcd(int a, int b)
{
    if (b == 0)
    {
		if (a < 0)
			return (-1 * a);
		return a;
	}
    return gcd(b, a % b);
}

void print_fraction(int num, int den)
{
    int div = gcd(num, den);
    num /= div;
    den /= div;

    if (den < 0)
	{
        num = -num;
        den = -den;
    }

    if (den == 1)
        std::cout << num;
    else
        std::cout << num << "/" << den;
}

int getSqrt(int n)
{
    if (n < 0)
        return -1;

    if (n == 0 || n == 1)
        return n;
    int i = 1;
	while (i <= n / 2)
	{
		if ((long long)i * i == n)
			return i;
		i++;
	}
	return -1;
}

void Equation::calculate_solution()
{
	if (_degree == 2)
	{
		calculate_discriminant();
		if (_discriminant == 0)
		{
			std::cout << "discriminant is 0, the only solution is : ";
			double solution = -_b / (2 * _a);
			std::cout << solution << std::endl;
		}
		else if (_discriminant > 0)
		{
			std::cout << "discriminant is strictly greater than 0, the two solution are : \n";
			int sqrt = getSqrt(_discriminant);
			std::cout << "SQRT : " << sqrt << std::endl;
			double solution = (-_b - sqrt) / (2 * _a);
			std::cout << _a << std::endl << _b << std::endl << _discriminant << std::endl;

			std::cout << solution << std::endl;
			solution = (-_b + sqrt) / (2 * _a);
			std::cout << solution << std::endl;
		}
		else
		{
			std::cout << "discriminant is strictly negative, the two complex solutions are: " << std::endl;
			double b = _b * -1;
			double a = _a * 2;
			int sqrt = getSqrt(_discriminant *- 1);
			std::cout << b << "/" << a << " + " << sqrt << "i/" << a << std::endl;
			std::cout << b << "/" << a << " - " << sqrt << "i/" << a << std::endl;
		}
	}
	else if (_degree == 1)
	{
		double solution = -1 * _c / _b;
		std::cout << "The solution is:\n" << solution << std::endl;
	}
	else
	{
		if (_c != 0)
			std::cout << "Equation has no solution" << std::endl;
		else
			std::cout << "Every number is solution of the equation" << std::endl;
	}

}

bool isoperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

char getNextopt(std::string equation)
{
	size_t i = 0;
	while(i < equation.length())
	{
		if (isoperator(equation[i]) || equation[i] == '=')
			return (equation[i]);
		i++;
	}
	return ('#');
}

std::string getNextvalue(std::string string)
{
	int i = 0;
	while (string[i])
	{
		while (string[i] != '+' && string[i] != '=' && string[i] != '-')
			i++;
	}
	return (string.substr(0, i));
}

int isnumber(std::string str)
{
	int i = 0;
	while (str[i])
	{
		if (!isdigit(str[i]))
			return 0;
		i++;
	}
	return 1;
}

void Equation::getValues(std::string equation)
{
	size_t i = 0;
	int expo = -1;
	int mult = 1;
	double value = 0;
	bool negative = false;
	while (i < equation.length())
	{
		expo = -1;
		if (equation[i] == '-' || equation[i] == '=')
			negative = !negative;
		if (isdigit(equation[i]) && (i <= equation.length() - 1 &&  equation[i + 1] != 'X'))
		{
			std::string str = equation.substr(i);
			if (getNextopt(str) == '+' || getNextopt(str) == '-' || getNextopt(str) == '=' || isnumber(equation.substr(i)))
			{
				expo = 0;
				value = equation[i] - '0';
				while (isdigit(equation[i + 1]))
				{
					value = value * 10 + equation[i + 1] - '0';
					i++;
				}
				if (negative)
		        	value = -value;
			}
		}
		else if (equation[i] == 'X')
		{
		    value = 0;
			if (i > 1 && ((isoperator(equation[i - 1]) || equation[i - 1] == '=' || equation[i - 1] == '^') && (isoperator(equation[i + 1]) || equation[i + 1] == '=' || equation[i + 1] == '^')))
				value = 1;
			else if (i == 0 && (isoperator(equation[i + 1]) || equation[i + 1] == '=' || equation[i + 1] == '^'))
				value = 1;
		    mult = 1;
		    size_t j = i;
		    while (j > 0 && (isdigit(equation[j - 1]) || equation[j - 1] == '/'))
		    {
				if (isdigit(equation[j - 1]))
				{
					value = (equation[j - 1] - '0') * mult + value;
					mult *= 10;
					j--;
				}
				else if (equation[j - 1] == '/')
				{
					int den = value;
					value = 0;
					int mult2 = 1;
					j--;
					while(isdigit(equation[j - 1]))
		        	{
						value = (equation[j - 1] - '0') * mult2 + value;
		        		mult2 *= 10;
		        		j--;
					}
					value = value / den;
				}
		    }
		    expo = 1;
		    if (i + 1 < equation.length() && equation[i + 1] == '^')
		        expo = equation[i + 2] - '0';
		    if (negative)
		        value = -value;
		}
		if (expo > _degree)
			_degree = expo;
		switch (expo)
		{
            case 0: _c += value; break;
            case 1: _b += value; break;
            case 2: _a += value; break;
        }
		i++;
	}
	std::cout << "A : " << _a << "\nB : " << _b << "\nC : " << _c << std::endl;
}

//23+1/2X*-2+42X^2

void Equation::print_reduced_form()
{
	std::cout << "Reduced form : ";
	if (_a != 0)
	{
		std::cout << _a << " * X^2 ";
		if (_b != 0 || _c != 0)
			std::cout << " + ";
	}
	if (_b != 0)
	{
		std::cout << _b << " * X^1 ";
		if (_c != 0)
			std::cout << " + ";
	}
	if (_c != 0)
		std::cout << _c << " * X^0 ";
	if (_a == 0 && _b == 0 && _c == 0)
		std::cout << "0 ";
	std::cout << "= 0" << std::endl;
	std::cout << "Polynomial degree: " << _degree << std::endl;
	if (_degree > 2)
		std::cout << "The polynomial degree is strictly greater than 2, I can't solve." << std::endl;
}


int Equation::check_equation(std::string equation)
{
	int count = 0;
	for (int i = 0; equation[i]; i++)
	{
		if(!isalnum(equation[i]) && (!isoperator(equation[i]) && equation[i] != '^' && equation[i] != '='))
			return (0);
		if (isalpha(equation[i]) && equation[i] != 'X')
			return (0);
		if (equation[i] == '=')
		{
			count++;
			_equal_index = i;
		}
	}
	if (count != 1)
		return (0);
	return (1);
}

std::string simplify_mult(std::string equation)
{
	size_t i = 0;
	std::string result;
	while (i < equation.size())
    {
		if (equation[i] == '*' && equation[i + 1] == 'X')
			i++;
		result += equation[i];
		i++;
	}
	return (result);
}

std::string simplify_operators(const std::string& equation)
{
    std::string result;
    size_t i = 0;

    while (i < equation.size())
    {
		if (i < equation.size() && (equation[i] == 'X' && equation[i + 1] == '^' && equation[i + 2] == '1'))
		{
			result += equation[i];
			i += 3;
		}
        if (isoperator(equation[i]) && (equation[i] == '+' || equation[i] == '-'))
        {
            int minus_count = 0;
            while (i < equation.size() && (equation[i] == '+' || equation[i] == '-'))
            {
                if (equation[i] == '-')
					minus_count++;
                i++;
            }
            if (minus_count % 2 == 0)
                result += '+';
            else
                result += '-';
        }
        else
        {
            result += equation[i];
            i++;
        }
    }
	result = simplify_mult(result);
    return result;
}

std::string remove_spaces(const std::string& str)
{
    std::string result;
    for (std::string::const_iterator it = str.begin(); it != str.end(); ++it) {
        if (!isspace(*it))
            result += *it;
    }
    return result;
}

int main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::string input;
		while (1)
		{
			std::cout << "Enter an equation please" << std::endl;
			std::getline(std::cin ,input);
			if (std::cin.eof())
			{
		        std::cout << "Bye :)" << std::endl;
				break;
			}
		}
	}
	else if (argc > 2)
	{
		std::cout << "usage : ./computor <equation>" << std::endl;
		return (0);
	}
	Equation eq;
	std::string equation = argv[1];
	equation = remove_spaces(equation);
	equation = simplify_operators(equation);
	if (!eq.check_equation(equation))
	{
		std::cout << "equation isn't valid" << std::endl;
		return (0);
	}
	eq.getValues(equation);
	eq.print_reduced_form();
	if (eq._degree <= 2)
		eq.calculate_solution();
	return (0);
}