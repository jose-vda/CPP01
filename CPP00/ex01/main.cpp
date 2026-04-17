#include "PhoneBook.hpp"
#include <iostream>

static Contact promptContact()
{
	Contact c;
	std::cout << "First name    : "; std::getline(std::cin, c.firstName);
	std::cout << "Last name     : "; std::getline(std::cin, c.lastName);
	std::cout << "Nickname      : "; std::getline(std::cin, c.nickname);
	std::cout << "Phone number  : "; std::getline(std::cin, c.phoneNumber);
	std::cout << "Darkest secret: "; std::getline(std::cin, c.darkestSecret);
	return c;
}

int main()
{
	PhoneBook	pb;
	std::string	cmd;

	while (true)
	{
		std::cout << "> ";
		if (!std::getline(std::cin, cmd))
			break;
		if (cmd == "ADD")
		{
			Contact c = promptContact();
			if (c.firstName.empty() || c.lastName.empty() || c.nickname.empty()
				|| c.phoneNumber.empty() || c.darkestSecret.empty())
			{
				std::cout << "All fields are required." << std::endl;
				continue;
			}
			pb.addContact(c);
		}
		else if (cmd == "SEARCH")
			pb.searchContacts();
		else if (cmd == "EXIT")
			break;
	}
	return 0;
}
