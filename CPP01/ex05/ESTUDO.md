# CPP01 - ex05: Harl 2.0

## O que o exercício pede

Criar a classe `Harl` com 4 métodos de reclamação (`debug`, `info`, `warning`, `error`). O método `complain(level)` chama o método correspondente ao nível passado.

A restrição principal: **não usar if/else if** para selecionar qual método chamar. Usar **ponteiros para funções membro**.

## O que o código faz

```cpp
void Harl::complain(std::string level)
{
    std::string levels[4] = {"DEBUG", "INFO", "WARNING", "ERROR"};
    void (Harl::*funcs[4])() = {&Harl::debug, &Harl::info, &Harl::warning, &Harl::error};

    for (int i = 0; i < 4; i++)
    {
        if (levels[i] == level)
        {
            (this->*funcs[i])();  // chama o método correspondente
            return;
        }
    }
}
```

### Sintaxe de ponteiro para função membro
```cpp
void (Harl::*funcs[4])()
//    ^^^^^^           ^^
//    classe           sem argumentos, retorna void
```

Declarar: `void (Classe::*ptr)() = &Classe::metodo;`
Chamar:   `(objeto.*ptr)()` ou `(ponteiro->*ptr)()`

## Conceitos-chave para a avaliação

### Ponteiros para funções membro (member function pointers)
São diferentes de ponteiros para funções livres porque precisam do contexto do objeto (`this`).

```cpp
// Função livre:
void (*f)() = &minhaFuncao;
f();

// Função membro:
void (Harl::*f)() = &Harl::debug;
Harl h;
(h.*f)();       // usando objeto
Harl *p = &h;
(p->*f)();      // usando ponteiro para objeto
```

### Por que isso é melhor que if/else?
Com ponteiros de função, você mapeia strings para funções numa estrutura de dados (array, map) e seleciona em O(n) sem encadear condicionais. Escala melhor e é mais fácil de estender.

### Array de ponteiros para funções membro
```cpp
void (Harl::*funcs[4])() = {
    &Harl::debug,
    &Harl::info,
    &Harl::warning,
    &Harl::error
};
```
`funcs[i]` é um ponteiro para o i-ésimo método. Para chamar: `(this->*funcs[i])()`.

### Por que os métodos são private?
`debug`, `info`, `warning`, `error` são detalhes de implementação. Só `complain` faz parte da interface pública. Encapsulamento.

### Alternativa com std::map (não usada aqui, mas útil saber)
```cpp
#include <map>
#include <functional>

std::map<std::string, void(Harl::*)()> dispatch = {
    {"DEBUG",   &Harl::debug},
    {"INFO",    &Harl::info},
    // ...
};
auto it = dispatch.find(level);
if (it != dispatch.end())
    (this->*(it->second))();
```
