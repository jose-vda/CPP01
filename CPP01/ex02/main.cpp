#include <iostream>
#include <string>

int main()
{
	std::string	str = "HI THIS IS BRAIN";
	std::string	*ptr = &str;
	std::string	&ref = str;

	std::cout << "Address of str : " << &str  << std::endl;
	std::cout << "Address via ptr: " << ptr   << std::endl;
	std::cout << "Address via ref: " << &ref  << std::endl;

	std::cout << "Value of str : " << str  << std::endl;
	std::cout << "Value via ptr: " << *ptr << std::endl;
	std::cout << "Value via ref: " << ref  << std::endl;

	return 0;
}
