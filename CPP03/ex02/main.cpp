#include "ScavTrap.hpp"
#include "FragTrap.hpp"

int main()
{
	ScavTrap st("ST-1");
	st.attack("target");
	st.guardGate();

	FragTrap ft("FT-1");
	ft.attack("target");
	ft.highFivesGuys();
	return 0;
}
