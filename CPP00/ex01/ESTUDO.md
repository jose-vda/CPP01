# CPP00 - ex01: My Awesome PhoneBook

## O que o exercício pede

Implementar uma agenda telefônica simples com no máximo **8 contatos**. O programa aceita 3 comandos:
- `ADD` — adiciona um contato (5 campos obrigatórios)
- `SEARCH` — exibe a lista e permite ver um contato pelo índice
- `EXIT` — encerra o programa

Regras importantes:
- Se já houver 8 contatos e um novo for adicionado, o **mais antigo é sobrescrito** (circular buffer).
- A exibição em `SEARCH` formata colunas de 10 caracteres; strings mais longas são **truncadas com `.`**.
- Nenhum campo pode ficar vazio.

## O que o código faz

### Contact.hpp
Struct/classe simples com 5 campos `std::string` públicos. Sem lógica própria.

### PhoneBook.hpp / PhoneBook.cpp

```cpp
class PhoneBook {
    Contact contacts[8];  // array fixo, máximo 8
    int count;            // quantos contatos existem (0-8)
    int oldest;           // índice do próximo a ser sobrescrito
};
```

**addContact**: insere no índice `oldest`, depois avança `oldest = (oldest + 1) % 8`. Garante o comportamento circular.

**searchContacts**: imprime tabela com `std::setw(10)` para alinhar colunas. Trunca strings > 10 chars (mostra 9 + "."). Lê o índice com `std::istringstream` para validar se é número inteiro.

**truncate**: função `static` local — não visível fora do `.cpp`. Retorna os primeiros 9 chars + "." se a string tiver mais de 10 caracteres.

### main.cpp
Loop infinito lendo comandos com `std::getline`. Ao receber `ADD`, chama `promptContact()` que lê cada campo. Valida que nenhum campo está vazio.

## Conceitos-chave para a avaliação

### Classes em C++
Uma `class` agrupa dados (atributos) e funções (métodos). Membros são `private` por padrão. `struct` é igual, mas `public` por padrão.

### Header Guards (`#ifndef / #define / #endif`)
Previnem que o mesmo header seja incluído múltiplas vezes na compilação, causando erros de redefinição.

```cpp
#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP
// conteúdo
#endif
```

### std::setw e std::iomanip
- `std::setw(n)` define a largura mínima do próximo campo impresso, alinhado à direita por padrão.
- Requer `#include <iomanip>`.

### std::getline vs cin >>
- `std::cin >> var` para na whitespace (espaço, enter).
- `std::getline(std::cin, var)` lê a linha inteira incluindo espaços.
- **Problema comum**: após `cin >>`, há um `\n` no buffer. Usar `std::getline` depois pode capturar essa linha vazia. A solução é usar `getline` consistentemente.

### std::istringstream
Permite tratar uma string como um stream de entrada para parsear inteiros, etc.

```cpp
std::istringstream ss("42");
int n;
ss >> n;  // n = 42
```

### Circular Buffer (buffer circular)
Técnica para usar um array fixo com sobrescrita do elemento mais antigo:
```cpp
oldest = (oldest + 1) % 8;  // volta a 0 depois de chegar a 7
```

### Funções static em .cpp
Uma função declarada `static` dentro de um `.cpp` tem **linkagem interna** — só é visível dentro daquele arquivo. Útil para helpers que não precisam ser expostos no `.hpp`.
