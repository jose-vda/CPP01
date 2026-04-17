# CPP03 - ex01: Serena, my love!

## O que o exercício pede

Criar `ScavTrap` que **herda** de `ClapTrap`. `ScavTrap` tem stats diferentes e um método exclusivo `guardGate()`. A cadeia de construtores e destrutores deve ser demonstrada.

**Stats de ScavTrap**: HP=100, Energy=50, AttackDamage=20.

## O que o código faz

### Herança
```cpp
class ScavTrap : public ClapTrap  // ScavTrap herda de ClapTrap
```

### Construtor — chama o construtor pai
```cpp
ScavTrap::ScavTrap(std::string name) : ClapTrap(name)  // chama ClapTrap(name) primeiro
{
    _hitPoints    = 100;  // sobrescreve os valores do ClapTrap
    _energyPoints = 50;
    _attackDamage = 20;
    std::cout << "ScavTrap " << _name << " constructed" << std::endl;
}
```
**Ordem**: ClapTrap construído → ScavTrap construído.

### Destrutor — ordem inversa
```cpp
ScavTrap::~ScavTrap() {
    std::cout << "ScavTrap " << _name << " destroyed" << std::endl;
}
```
**Ordem**: ScavTrap destruído → ClapTrap destruído (automático).

### attack — versão própria do ScavTrap
```cpp
void ScavTrap::attack(const std::string &target) {
    // lógica igual mas com mensagem "ScavTrap"
}
```

### Operador de atribuição — delega ao pai
```cpp
ScavTrap &ScavTrap::operator=(const ScavTrap &other) {
    ClapTrap::operator=(other);  // copia atributos do pai
    return *this;
}
```

## Conceitos-chave para a avaliação

### Herança pública
```cpp
class Filha : public Mae
```
- Todos os membros `public` da Mae ficam `public` na Filha.
- Todos os membros `protected` da Mae ficam `protected` na Filha.
- Membros `private` da Mae são inacessíveis diretamente na Filha.

### Ordem de construção e destrução
Sempre:
1. Construtor da **base** (ClapTrap) primeiro.
2. Depois construtor da **derivada** (ScavTrap).

Destruição na **ordem inversa**:
1. Destrutor da **derivada** (ScavTrap) primeiro.
2. Depois destrutor da **base** (ClapTrap).

Isso garante que a base esteja pronta quando a derivada é construída.

### Por que chamar o construtor pai na lista de inicialização?
```cpp
ScavTrap::ScavTrap(std::string name) : ClapTrap(name)
```
O construtor da classe base deve ser chamado na **lista de inicialização**. Se não for chamado explicitamente, o compilador chama o construtor padrão da base.

### Override de método (sem virtual aqui)
`ScavTrap` redefine `attack`. Como não há `virtual` em `ClapTrap::attack`, isso é **hiding** (esconder), não polimorfismo real. Com um ponteiro `ClapTrap*` apontando para `ScavTrap`, `attack` da base seria chamada — não a da derivada. Polimorfismo real vem no CPP04.

### Por que os atributos são protected?
`_hitPoints`, `_energyPoints`, `_attackDamage` são `protected` em `ClapTrap`. Isso permite que `ScavTrap` os sobrescreva diretamente no construtor.
