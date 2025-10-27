#include "computorv1.hpp"

double calculate_discriminant(int a, int b, int c)
{
}

int main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::string input;
		while (1)
		{
			std::cout << "Type ADD or SEARCH or EXIT" << std::endl;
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
		return;
	}

	

}