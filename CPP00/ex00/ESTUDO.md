# CPP00 - ex00: Megaphone

## O que o exercício pede

Criar um programa que recebe argumentos da linha de comando e imprime tudo em **letras maiúsculas**. Se nenhum argumento for passado, imprime uma mensagem padrão de barulho.

## O que o código faz

```
./megaphone "hello world" "foo"
```
Saída: `HELLO WORLDFOO`

```
./megaphone
```
Saída: `* LOUD AND UNBEARABLE FEEDBACK NOISE *`

### Passo a passo do código

1. Verifica se `argc == 1` (nenhum argumento) → imprime mensagem padrão.
2. Itera por todos os argumentos (`argv[1]` até `argv[argc-1]`).
3. Para cada caractere de cada argumento, aplica `std::toupper()` e imprime.
4. No final, imprime `std::endl`.

### Funções-chave usadas

| Função | Header | O que faz |
|---|---|---|
| `std::toupper(c)` | `<cctype>` | Converte um char para maiúsculo |
| `std::cout` | `<iostream>` | Saída padrão em C++ |
| `std::endl` | `<iostream>` | Quebra de linha + flush do buffer |

## Conceitos-chave para a avaliação

### argc e argv
- `argc` = número de argumentos (inclui o nome do programa, então `argc == 1` significa sem argumentos).
- `argv` = array de strings (C-style `char*`).
- `argv[0]` = nome do executável, `argv[1]` = primeiro argumento real.

### Por que `(char)std::toupper(...)`?
`toupper` retorna `int`, então o cast para `char` é necessário para imprimir corretamente o caractere.

### std::cout vs printf
Em C++ usa-se `std::cout` (do namespace `std`), não `printf`. O operador `<<` encadeia valores para a saída.

### Por que `#include <cctype>` e não `<ctype.h>`?
Em C++, os headers C são prefixados com `c` e sem `.h`. Ambos funcionam, mas `<cctype>` é o padrão C++.
