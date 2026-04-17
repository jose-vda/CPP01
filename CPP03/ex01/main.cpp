#include "ScavTrap.hpp"

int main()
{
	ScavTrap st("ST-1");
	st.attack("enemy");
	st.takeDamage(30);
	st.beRepaired(20);
	st.guardGate();
	return 0;
}
