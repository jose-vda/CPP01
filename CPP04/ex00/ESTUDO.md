# CPP04 - ex00: Polymorphism

## O que o exercício pede

Criar as classes `Animal`, `Dog`, `Cat` com **polimorfismo real** usando funções `virtual`. Criar também `WrongAnimal` e `WrongCat` **sem** `virtual` para demonstrar o comportamento incorreto.

O objetivo: entender que `virtual` é essencial para o comportamento polimórfico funcionar com ponteiros/referências da classe base.

## O que o código faz

### Animal — com virtual
```cpp
class Animal {
public:
    virtual void makeSound() const;  // virtual!
    virtual ~Animal();               // destrutor virtual!
protected:
    std::string _type;
};
```

### Dog e Cat — override
```cpp
void Cat::makeSound() const { std::cout << "Meow!" << std::endl; }
void Dog::makeSound() const { std::cout << "Woof!" << std::endl; }
```

### Polimorfismo em ação (main)
```cpp
const Animal *j = new Dog();
const Animal *i = new Cat();

i->makeSound();  // imprime "Meow!" (Cat::makeSound chamado)
j->makeSound();  // imprime "Woof!" (Dog::makeSound chamado)
```
O compilador usa a **vtable** para decidir em runtime qual método chamar.

### WrongAnimal — sem virtual
```cpp
class WrongAnimal {
public:
    void makeSound() const;  // NÃO é virtual
};
```

```cpp
const WrongAnimal *wc = new WrongCat();
wc->makeSound();  // imprime "..." (WrongAnimal::makeSound chamado, NÃO WrongCat!)
```
Sem `virtual`, o compilador usa o **tipo estático** (do ponteiro), não o tipo dinâmico (do objeto real).

## Conceitos-chave para a avaliação

### Polimorfismo
Capacidade de um ponteiro/referência da classe base chamar o método correto da classe derivada em **tempo de execução** (runtime).

Requer:
1. `virtual` na declaração do método na classe base.
2. Sobrescrita do método na classe derivada.
3. Acesso via ponteiro ou referência da classe base.

### virtual e vtable
Quando um método é `virtual`, o compilador cria uma **vtable** (tabela de ponteiros para funções) para a classe. Cada objeto tem um ponteiro oculto para a vtable da sua classe real. Em runtime, o método correto é encontrado pela vtable.

### Por que o destrutor deve ser virtual?
```cpp
virtual ~Animal();
```
```cpp
Animal *a = new Dog();
delete a;  // sem virtual ~Animal, apenas ~Animal é chamado, ~Dog NÃO é chamado → leak!
```
Com `virtual ~Animal()`, `delete a` chama `~Dog()` e depois `~Animal()` — correto.

**Regra**: qualquer classe com métodos `virtual` deve ter destrutor `virtual`.

### Tipo estático vs tipo dinâmico
```cpp
Animal *ptr = new Dog();
// Tipo estático de ptr: Animal*
// Tipo dinâmico (em runtime): Dog
```
- Sem `virtual`: o compilador usa o **tipo estático** → chama `Animal::makeSound`.
- Com `virtual`: o runtime usa o **tipo dinâmico** → chama `Dog::makeSound`.

### WrongAnimal demonstra o problema
```cpp
const WrongAnimal *wc = new WrongCat();
wc->makeSound();  // "..." (WrongAnimal), NÃO "Meow!" (WrongCat)
```
Isso é o **slicing de comportamento** — o comportamento correto da subclasse é perdido.

### override (C++11)
Boa prática: usar `override` nas subclasses para o compilador verificar que você está realmente sobrescrevendo:
```cpp
void makeSound() const override;  // erro se a base não tiver virtual makeSound
```
