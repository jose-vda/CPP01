# CPP04 - ex02: Abstract class

## O que o exercício pede

Tornar `Animal` uma **classe abstrata** declarando `makeSound` como **função puramente virtual** (`= 0`). Isso impede a criação direta de objetos `Animal`.

A linha `Animal a;` no main deve causar **erro de compilação**.

## O que o código faz

### Animal.hpp — função puramente virtual
```cpp
class Animal {
public:
    virtual ~Animal();
    virtual void makeSound() const = 0;  // = 0 → puramente virtual → classe abstrata
    std::string getType() const;
protected:
    std::string _type;
};
```

### Animal.cpp — sem implementação de makeSound
```cpp
// Animal::makeSound NÃO existe aqui
// Apenas construtor, destrutor, getType
```

### Dog e Cat — obrigados a implementar makeSound
```cpp
void Cat::makeSound() const { std::cout << "Meow!" << std::endl; }
void Dog::makeSound() const { std::cout << "Woof!" << std::endl; }
```
Se não implementarem, também serão abstratas e não poderão ser instanciadas.

### main.cpp
```cpp
// Animal a;  // ERRO DE COMPILAÇÃO: cannot instantiate abstract class
const Animal *animals[10];
// ... funciona normalmente com Dog e Cat
```

## Conceitos-chave para a avaliação

### Classe abstrata (Abstract Class)
Uma classe com pelo menos um método **puramente virtual** (`= 0`).
- **Não pode ser instanciada diretamente**.
- Serve como **contrato** que as subclasses devem cumprir.
- Pode ter atributos, construtores, e outros métodos normais.

```cpp
virtual void makeSound() const = 0;  // puramente virtual
```

### Função puramente virtual vs virtual normal

| | `virtual void f()` | `virtual void f() = 0` |
|---|---|---|
| Pode ter implementação | Sim | Tecnicamente sim, mas raramente |
| Subclasse é obrigada a implementar | Não | Sim (senão vira abstrata) |
| Pode instanciar a classe | Sim | Não |

### Interface vs Classe Abstrata Parcial
- **Interface pura**: todos os métodos são `= 0` (nenhuma implementação).
- **Classe abstrata parcial**: alguns métodos têm implementação, outros são `= 0`.

`Animal` com `getType()` implementado é abstrata parcial.

### Por que usar classes abstratas?
1. **Garantir contrato**: toda subclasse de `Animal` DEVE implementar `makeSound`.
2. **Prevenir instâncias sem sentido**: um `Animal` genérico não tem som definido.
3. **Design polimórfico limpo**: código que aceita `Animal*` funciona com qualquer subclasse.

### Diferença entre ex01 e ex02
- **ex01**: `Animal::makeSound()` tem implementação (imprime "..."). Pode criar `Animal`.
- **ex02**: `Animal::makeSound() = 0`. **Não** pode criar `Animal`. Subclasses são forçadas a implementar.

### Verificar no compilador
```cpp
Animal a;   // error: cannot declare variable 'a' to be of abstract type 'Animal'
// note: because the following virtual functions are pure within 'Animal':
// note: virtual void Animal::makeSound() const
```

### Destrutor virtual em classe abstrata
**Sempre** declare o destrutor como `virtual` em classes abstratas:
```cpp
virtual ~Animal();
```
Mesmo que a classe base não tenha recursos para liberar, o destrutor virtual garante que o destrutor correto da subclasse seja chamado ao fazer `delete` via ponteiro da base.
