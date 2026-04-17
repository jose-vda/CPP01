# CPP03 - ex02: Repetita iuvant

## O que o exercício pede

Criar `FragTrap` que também herda de `ClapTrap` (irmã de `ScavTrap`). O exercício reforça a herança simples e a prática de implementar corretamente a OCF em classes derivadas.

**Stats de FragTrap**: HP=100, Energy=100, AttackDamage=30.
**Método exclusivo**: `highFivesGuys()`.

## O que o código faz

### FragTrap
Segue exatamente o mesmo padrão de `ScavTrap`:

```cpp
FragTrap::FragTrap(std::string name) : ClapTrap(name)
{
    _hitPoints    = 100;
    _energyPoints = 100;
    _attackDamage = 30;
    std::cout << "FragTrap " << _name << " constructed" << std::endl;
}

void FragTrap::highFivesGuys() {
    std::cout << "FragTrap " << _name << " requests a high five!" << std::endl;
}
```

### Hierarquia
```
ClapTrap
├── ScavTrap   (HP=100, E=50, AD=20, método: guardGate)
└── FragTrap   (HP=100, E=100, AD=30, método: highFivesGuys)
```

## Conceitos-chave para a avaliação

### Comparação ScavTrap vs FragTrap

| | ClapTrap | ScavTrap | FragTrap |
|---|---|---|---|
| HP | 10 | 100 | 100 |
| Energy | 10 | 50 | 100 |
| AttackDamage | 0 | 20 | 30 |
| Método especial | — | guardGate | highFivesGuys |

### OCF em subclasses — o que é necessário
1. **Construtor**: chamar construtor da base na lista de inicialização.
2. **Construtor de cópia**: chamar cópia da base: `FragTrap(const FragTrap &o) : ClapTrap(o)`.
3. **Operador de atribuição**: chamar operador da base: `ClapTrap::operator=(other)`.
4. **Destrutor**: apenas o destrutor da derivada. O da base é chamado automaticamente.

### Herança simples vs herança múltipla
Este exercício usa **herança simples** (uma classe base). O CPP04 avançará para entender o problema do **diamante** com herança múltipla (virtual inheritance).

### Reaproveitamento de código pela herança
`FragTrap` não precisa reimplementar `takeDamage` e `beRepaired` — herda da `ClapTrap`. Isso é o principal benefício da herança: reutilização de código.

### Visibilidade após herança pública
```
ClapTrap::_name         → protected → acessível em FragTrap
ClapTrap::attack()      → public    → acessível em FragTrap e externamente
ClapTrap::_hitPoints    → protected → acessível em FragTrap
```
