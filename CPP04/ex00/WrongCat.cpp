#include "WrongCat.hpp"
#include <iostream>

WrongCat::WrongCat() { _type = "WrongCat"; std::cout << "WrongCat constructed" << std::endl; }
WrongCat::WrongCat(const WrongCat &o) : WrongAnimal(o) { std::cout << "WrongCat copy constructed" << std::endl; }
WrongCat &WrongCat::operator=(const WrongCat &o) { WrongAnimal::operator=(o); return *this; }
WrongCat::~WrongCat() { std::cout << "WrongCat destroyed" << std::endl; }

void WrongCat::makeSound() const { std::cout << "Meow!" << std::endl; }
