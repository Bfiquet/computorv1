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

void print_fraction(int num, int den, int complex)
{
    if (den == 0)
    {
        std::cerr << "Error: division by zero" << std::endl;
        return;
    }
    int div = gcd(abs(num), abs(den));
    if (div != 0)
    {
        num /= div;
        den /= div;
    }
    if (den < 0)
    {
        num = -num;
        den = -den;
    }
    if (!complex)
    {
        if (den == 1)
            std::cout << num;
        else
            std::cout << num << "/" << den;
        return;
    }
    if (num == 0)
        return;
    if (num == 1)
        std::cout << "i";
    else if (num == -1)
        std::cout << "-i";
    else if (den == 1)
        std::cout << num << "i";
    else
        std::cout << num << "i/" << den;
}

SimplifiedSqrt getSqrt(int n)
{
    SimplifiedSqrt result;
    result.coefficient = 1;
    result.radicand = 1;

	if (n == 0)
	{
	    result.coefficient = 0;
	    result.radicand = 1;
	    return result;
	}
	if (n < 0)
	{
		result.coefficient = -1;
	    return result;
	}
    int divisor = 2;
    while (n > 1)
    {
        int count = 0;
        while (n % divisor == 0)
        {
            n /= divisor;
            count++;
        }
        for (int i = 0; i < count / 2; i++)
            result.coefficient *= divisor;
        if (count % 2 != 0)
            result.radicand *= divisor;

        divisor++;
    }
    return result;
}

void print_coeffinary(int value)
{
    if (value == 1)
        std::cout << "i";
    else if (value == -1)
        std::cout << "-i";
    else
        std::cout << value << "i";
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
			std::cout << "discriminant is strictly greater than 0, the two solutions are : \n";
			SimplifiedSqrt sqrt = getSqrt(_discriminant);
			if (sqrt.radicand == 1)
			{
				double sol1 = (-_b - sqrt.coefficient);
            	double sol2 = (-_b + sqrt.coefficient);
				print_fraction(sol1, (2.0 * _a), 0);
				std:: cout << std::endl;
                print_fraction(sol2, (2.0 * _a), 0);
				std:: cout << std::endl;
			}
			else
			{
				if (_b != 0)
				{
					std::cout << "(" << -_b << " - " << sqrt.coefficient << "√" << sqrt.radicand << ") / " << (2.0 * _a) << "\n";
					std::cout << "(" << -_b << " + " << sqrt.coefficient << "√" << sqrt.radicand << ") / " << (2.0 * _a) << std::endl;
				}
				else
				{
					std::cout << sqrt.coefficient << "√" << sqrt.radicand << " / " << (2.0 * _a) << "\n";
					std::cout << "- " << sqrt.coefficient << "√" << sqrt.radicand << " / " << (2.0 * _a) << std::endl;
				}
			}
		}
		else
		{
			std::cout << "discriminant is strictly negative, the two complex solutions are: " << std::endl;
			SimplifiedSqrt sqrt = getSqrt(-1 * _discriminant);
			if (sqrt.radicand == 1)
			{
			    double divisor = gcd(gcd(abs(_b), sqrt.coefficient), abs(2 * _a));
				double num = -_b;
				double coeff = sqrt.coefficient;
				double den = (2 * _a);
				if (divisor != 0)
				{
					num /= divisor;
					coeff /= divisor;
					den /= divisor;
				}
				if (den < 0)
				{
					num *= -1;
					coeff *= -1;
					den *= -1;
				}
				for (int i = 0; i < 2; i++)
    			{
    			    int current_coeff = (i == 0) ? -coeff : coeff;
    			    if (num != 0)
    			        std::cout << num;
    			    if (current_coeff > 0 && num != 0)
    			        std::cout << " + ";
    			    else if (current_coeff < 0 && num != 0)
    			        std::cout << " - ";
    			    if (num == 0 && current_coeff < 0)
    			        std::cout << "-";
    			    int abs_coeff = abs(current_coeff);
    			    if (abs_coeff != 1)
    			        std::cout << abs_coeff;
    			    std::cout << "i";
					if (den != 1)
						std::cout << " / " << den;
					std::cout << std::endl;
				}
			}
			else
			{
				if (sqrt.coefficient != 1)
				{
					std::cout << "(" << -_b << " - " << sqrt.coefficient << "i√" << sqrt.radicand << ") / " << (2.0 * _a) << "\n";
					std::cout << "(" << -_b << " + " << sqrt.coefficient << "i√" << sqrt.radicand << ") / " << (2.0 * _a) << std::endl;
				}
				else
				{
					std::cout << "(" << -_b << " - " << "i√" << sqrt.radicand << ") / " << (2.0 * _a) << "\n";
					std::cout << "(" << -_b << " + " << "i√" << sqrt.radicand << ") / " << (2.0 * _a) << std::endl;
				}
			}
		}
	}
	else if (_degree == 1)
	{
		double solution = -1 * _c / _b;
		std::cout << "The solution is:\n";
		if (solution == -0)
			solution = 0;
		if (solution == (int)solution)
			std::cout << solution << std::endl;
		else 
		{
			print_fraction(-1 * _c, _b, 0);
			std::cout << std::endl;
		}
	}
	else
	{
		if (_c != 0)
			std::cout << "Equation has no solution" << std::endl;
		else
			std::cout << "Every number is solution of the equation" << std::endl;
	}
}

bool isoperator(char c)
{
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
	bool minus = false;
	while (i < equation.length())
	{
		expo = -1;
		int tmp_value = 1;
		if (isdigit(equation[i]) && (i <= equation.length() - 1 &&  equation[i + 1] != 'X'))
		{
			std::string str = equation.substr(i);
			if (getNextopt(str) == '*')
			{
				while (isdigit(equation[i]))
				{
					tmp_value = 0;
					tmp_value = tmp_value * 10 + equation[i] - '0';
					i++;
				}
				i++;
			}
			str = equation.substr(i);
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
			i++;
		}
		else if (equation[i + 1] == 'X')
			i++;
		if (equation[i] == 'X')
		{
			if (i >= 1 && equation[i - 1] == '-')
				minus = !minus;
		    value = 0;
			if (i >= 1 && ((isoperator(equation[i - 1]) || equation[i - 1] == '=')))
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
			{
		        expo = equation[i + 2] - '0';
				i += 2;
			}
		    if (negative)
		        value = -value;
		}
		if (minus)
		{
			minus = false;
			value *= -1; 
		}
		switch (expo)
		{
			default: if (expo > _degree) _degree = expo; break;
    	    case 0: _c += value * tmp_value; break;
    	    case 1: _b += value * tmp_value; break;
    	    case 2: _a += value * tmp_value; break;
    	}
		if (equation[i] == '=')
			negative = !negative;
		if (equation[i] == '-')
			minus = true;
		i++;
	}
	if (_degree < 3)
	{
		if (_a)
			_degree = 2;
		else if (_b)
			_degree = 1;
		else
			_degree = 0;
	}
	std::cout << "A : " << _a << "\nB : " << _b << "\nC : " << _c << std::endl;
}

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
	for (size_t i = 0; i < equation.length(); i++)
	{
		if (equation[i] == '^')
		{
			if (i == 0 || i == equation.length() - 1)
				return (0);
			if (equation[i - 1] != 'X' || !isdigit(equation[i + 1]))
				return (0);
			i += 2;
			if (i < equation.length() && (!isoperator(equation[i]) && equation[i] != '='))
				return (0);
		}
		if (i < equation.length())
		{			
			if(!isalnum(equation[i]) && (!isoperator(equation[i]) && equation[i] != '^' && equation[i] != '='))
				return (0);
			if (isalpha(equation[i]) && equation[i] != 'X')
				return (0);
			if (isoperator(equation[i]) && ((i == 0 && equation[i] != '-') || (i == equation.length()-1 || equation[i + 1] == '=')))
				return (0);
			if (equation[i] == 'X')
			{
				if (i < equation.length() - 1 && (equation[i + 1] != '^' && (!isoperator(equation[i + 1]) && equation[i + 1] != '=')))
					return 0;
			}
			if (equation[i] == '=')
			{
				if (i == equation.length() - 1)
					return (0);
				count++;
				_equal_index = i;
			}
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
	if (!eq.check_equation(equation))
	{
		std::cout << "Invalid equation " << std::endl;
		return (0);
	}
	equation = simplify_operators(equation);
	eq.getValues(equation);
	eq.print_reduced_form();
	if (eq._degree <= 2)
		eq.calculate_solution();
	return (0);
}
