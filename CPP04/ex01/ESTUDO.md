# CPP04 - ex01: I don't want to set the world on fire

## O que o exercício pede

Adicionar uma classe `Brain` com 100 ideias (`std::string ideas[100]`). `Dog` e `Cat` devem ter um **ponteiro para Brain** alocado no heap. Demonstrar que a cópia de `Dog` ou `Cat` é uma **deep copy** (cópia profunda), não shallow copy.

## O que o código faz

### Brain
```cpp
class Brain {
public:
    std::string ideas[100];
    // OCF completa com cópia dos 100 elementos
};

Brain &Brain::operator=(const Brain &o) {
    if (this != &o)
        for (int i = 0; i < 100; i++) ideas[i] = o.ideas[i];
    return *this;
}
```

### Dog / Cat com Brain no heap
```cpp
// construtor
Dog::Dog() : _brain(new Brain()) {
    _type = "Dog";
}

// destrutor — libera o Brain
Dog::~Dog() {
    delete _brain;
}

// cópia profunda — cria um novo Brain e copia o conteúdo
Dog::Dog(const Dog &o) : Animal(o), _brain(new Brain(*o._brain)) {}

Dog &Dog::operator=(const Dog &o) {
    if (this != &o) {
        Animal::operator=(o);
        delete _brain;
        _brain = new Brain(*o._brain);  // novo Brain, conteúdo copiado
    }
    return *this;
}
```

### main — demonstra deep copy
```cpp
Dog d1;
Dog d2(d1);   // d2._brain é um objeto DIFERENTE de d1._brain, mas com o mesmo conteúdo
d2.makeSound();
```

## Conceitos-chave para a avaliação

### Shallow copy vs Deep copy

**Shallow copy** (padrão do compilador):
```cpp
Dog d2 = d1;
// d2._brain == d1._brain  (mesmo endereço!)
// Deletar d1 invalida d2._brain → double-free → crash
```

**Deep copy** (o que implementamos):
```cpp
_brain = new Brain(*o._brain);  // NOVO objeto, conteúdo copiado
// d2._brain != d1._brain (endereços diferentes)
// Independentes — deletar um não afeta o outro
```

### Regra dos 3 (Rule of Three)
Se uma classe precisa de um dentre os três, precisa dos três:
1. Destrutor customizado (`~Dog()` faz `delete _brain`)
2. Construtor de cópia customizado (deep copy do Brain)
3. Operador de atribuição customizado (deep copy do Brain)

Se você define o destrutor mas não os outros dois, o compilador gera cópia shallow → bug.

### Por que `delete _brain` antes de `new` no operador de atribuição?
```cpp
Dog &Dog::operator=(const Dog &o) {
    delete _brain;           // libera o Brain antigo (evita leak)
    _brain = new Brain(*o._brain);  // aloca um novo
}
```
Se não deletar primeiro, o Brain antigo fica perdido na memória (leak).

### Por que não usar `Brain brain` (direto, sem ponteiro)?
O exercício exige ponteiro para heap para demonstrar a necessidade de gerenciamento manual de memória e deep copy. Com valor direto, a cópia seria automática pelo compilador.

### Array de ponteiros polimórficos
```cpp
const Animal *animals[10];
for (int i = 0; i < 5; i++)  animals[i] = new Dog();
for (int i = 5; i < 10; i++) animals[i] = new Cat();

for (int i = 0; i < 10; i++) {
    animals[i]->makeSound();  // Dog: Woof!, Cat: Meow!
    delete animals[i];         // virtual ~Animal → chama destrutor correto
}
```
Demonstra polimorfismo + destruição correta com destrutor virtual.
