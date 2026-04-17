# CPP01 - ex03: Unnecessary violence

## O que o exercício pede

Criar as classes `Weapon`, `HumanA` e `HumanB`. Ambos os humanos atacam com uma arma. A diferença crucial é:
- `HumanA` **sempre tem** uma arma → usa **referência** (`Weapon &_weapon`).
- `HumanB` pode ou não ter uma arma → usa **ponteiro** (`Weapon *_weapon`).

Quando a arma tem seu tipo alterado com `setType`, o `attack()` deve refletir o novo tipo automaticamente.

## O que o código faz

### Weapon
```cpp
const std::string &getType() const;  // retorna referência constante (evita cópia)
void setType(std::string type);       // muda o tipo da arma
```

### HumanA — usa referência
```cpp
// .hpp
Weapon &_weapon;   // referência: sempre válida, não pode ser NULL

// construtor inicializa a referência na lista de inicialização
HumanA::HumanA(std::string name, Weapon &weapon) : _name(name), _weapon(weapon) {}

// attack usa a referência diretamente
void HumanA::attack() const {
    std::cout << _name << " attacks with their " << _weapon.getType() << std::endl;
}
```

### HumanB — usa ponteiro
```cpp
// .hpp
Weapon *_weapon;   // ponteiro: pode ser NULL (sem arma)

HumanB::HumanB(std::string name) : _name(name), _weapon(NULL) {}

void HumanB::setWeapon(Weapon &weapon) { _weapon = &weapon; }

void HumanB::attack() const {
    if (!_weapon) { std::cout << _name << " has no weapon!" << std::endl; return; }
    std::cout << _name << " attacks with their " << _weapon->getType() << std::endl;
}
```

### No main — quando `setType` é chamado, ambos refletem automaticamente
```cpp
Weapon club("crude spiked club");
HumanA bob("Bob", club);
bob.attack();              // "...crude spiked club"
club.setType("some other club");
bob.attack();              // "...some other club"  ← referência vê a mudança
```

## Conceitos-chave para a avaliação

### Por que HumanA usa referência e HumanB usa ponteiro?

| | HumanA | HumanB |
|---|---|---|
| Sempre tem arma? | Sim (passada no construtor) | Não necessariamente |
| Pode ser reassignado? | Não (referência é fixa) | Sim (`setWeapon`) |
| Tipo do membro | `Weapon &_weapon` | `Weapon *_weapon` |

A referência é ideal para `HumanA` porque:
1. Garantidamente válida — não precisa checar NULL.
2. Deve ser inicializada no construtor (força o design correto).

O ponteiro é necessário para `HumanB` porque:
1. Pode começar como `NULL` (sem arma).
2. Pode ser alterado depois com `setWeapon`.

### Por que a referência reflete mudanças na arma?
Porque `Weapon &_weapon` **é** o mesmo objeto que `club`. Quando `club.setType(...)` é chamado, o membro `_weapon` de `HumanA` aponta para o mesmo objeto — não é uma cópia.

### Retornar referência constante: `const std::string &getType()`
- Evita copiar a string a cada chamada.
- `const` garante que quem recebe não pode modificar o valor interno.
- Padrão em C++ para getters de tipos com custo de cópia (strings, vetores, etc.).

### Referências em membros de classe
**Atenção**: uma referência como membro de classe **deve ser inicializada na lista de inicialização** do construtor. Não pode ser feita no corpo:
```cpp
// CORRETO:
HumanA::HumanA(std::string name, Weapon &weapon) : _weapon(weapon) {}

// ERRADO (não compila):
HumanA::HumanA(std::string name, Weapon &weapon) {
    _weapon = weapon;  // erro: referência não inicializada
}
```
