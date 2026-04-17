#include "ClapTrap.hpp"

int main()
{
	ClapTrap ct("CT-1");
	ct.attack("enemy");
	ct.takeDamage(5);
	ct.beRepaired(3);
	ct.takeDamage(10);
	ct.beRepaired(1);
	return 0;
}
