# CPP03 - ex00: Aaaaand... OPEN!

## O que o exercício pede

Criar a classe `ClapTrap` com atributos de combate e 3 ações: `attack`, `takeDamage`, `beRepaired`. A classe deve seguir a OCF (Forma Canônica Ortodoxa).

**Stats iniciais**: HP=10, Energy=10, AttackDamage=0.

## O que o código faz

```cpp
ClapTrap::ClapTrap(std::string name)
    : _name(name), _hitPoints(10), _energyPoints(10), _attackDamage(0) {}
```

### attack
```cpp
void ClapTrap::attack(const std::string &target) {
    if (_energyPoints == 0 || _hitPoints == 0) { /* não pode */ return; }
    _energyPoints--;
    // imprime mensagem de ataque
}
```
Custa 1 ponto de energia. Não funciona se HP ou energia estiverem em 0.

### takeDamage
```cpp
void ClapTrap::takeDamage(unsigned int amount) {
    if (amount >= _hitPoints) _hitPoints = 0;
    else _hitPoints -= amount;
}
```
Não deixa HP ficar negativo (unsigned int).

### beRepaired
```cpp
void ClapTrap::beRepaired(unsigned int amount) {
    if (_energyPoints == 0 || _hitPoints == 0) { /* não pode */ return; }
    _energyPoints--;
    _hitPoints += amount;
}
```
Cura HP, mas custa 1 ponto de energia.

## Conceitos-chave para a avaliação

### protected vs private
```cpp
protected:
    std::string   _name;
    unsigned int  _hitPoints;
    // ...
```
- `private`: só a classe atual acessa.
- `protected`: a classe atual **e suas subclasses** acessam.
- `public`: todos acessam.

Por que `protected` aqui? Para que `ScavTrap` e `FragTrap` (subclasses) possam ler/modificar `_hitPoints`, `_energyPoints`, etc.

### unsigned int vs int
`unsigned int` não pode ser negativo. Para HP e dano faz sentido semanticamente. **Cuidado**: subtração com unsigned pode causar underflow (se `0 - 1 = 4294967295`). Por isso a verificação antes de subtrair.

### OCF com herança em mente
Os atributos sendo `protected` (não `private`) é uma decisão de design para herança. A OCF completa é implementada desde já para servir de base para os próximos exercícios.
