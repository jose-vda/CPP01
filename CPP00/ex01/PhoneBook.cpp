#include "PhoneBook.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

PhoneBook::PhoneBook() : count(0), oldest(0) {}

void PhoneBook::addContact(const Contact &c)
{
	contacts[oldest] = c;
	oldest = (oldest + 1) % 8;
	if (count < 8)
		count++;
}

static std::string truncate(const std::string &s)
{
	if (s.length() > 10)
		return s.substr(0, 9) + ".";
	return s;
}

void PhoneBook::searchContacts() const
{
	if (count == 0)
	{
		std::cout << "Phone book is empty." << std::endl;
		return;
	}
	std::cout << std::setw(10) << "index" << "|"
		<< std::setw(10) << "first name" << "|"
		<< std::setw(10) << "last name" << "|"
		<< std::setw(10) << "nickname" << std::endl;
	for (int i = 0; i < count; i++)
	{
		std::cout << std::setw(10) << i << "|"
			<< std::setw(10) << truncate(contacts[i].firstName) << "|"
			<< std::setw(10) << truncate(contacts[i].lastName) << "|"
			<< std::setw(10) << truncate(contacts[i].nickname) << std::endl;
	}
	std::cout << "Enter index: ";
	std::string line;
	if (!std::getline(std::cin, line))
		return;
	std::istringstream ss(line);
	int idx;
	if (!(ss >> idx) || idx < 0 || idx >= count)
	{
		std::cout << "Invalid index." << std::endl;
		return;
	}
	displayContact(idx);
}

void PhoneBook::displayContact(int index) const
{
	std::cout << "First name   : " << contacts[index].firstName << std::endl;
	std::cout << "Last name    : " << contacts[index].lastName << std::endl;
	std::cout << "Nickname     : " << contacts[index].nickname << std::endl;
	std::cout << "Phone number : " << contacts[index].phoneNumber << std::endl;
	std::cout << "Darkest secret: " << contacts[index].darkestSecret << std::endl;
}
