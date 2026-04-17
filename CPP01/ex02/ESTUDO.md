# CPP01 - ex02: HI THIS IS BRAIN

## O que o exercício pede

Criar uma `std::string`, um **ponteiro** para ela e uma **referência** para ela. Imprimir:
1. O **endereço de memória** de cada um (devem ser iguais).
2. O **valor** de cada um (todos mostram a mesma string).

O objetivo é entender a diferença entre ponteiros e referências.

## O que o código faz

```cpp
std::string  str = "HI THIS IS BRAIN";
std::string *ptr = &str;    // ponteiro: armazena o endereço de str
std::string &ref = str;     // referência: outro nome para str

// Endereços (todos iguais — apontam para o mesmo objeto)
std::cout << &str  << std::endl;  // endereço de str
std::cout << ptr   << std::endl;  // valor do ponteiro = endereço de str
std::cout << &ref  << std::endl;  // endereço de ref = endereço de str

// Valores (todos "HI THIS IS BRAIN")
std::cout << str   << std::endl;
std::cout << *ptr  << std::endl;  // desreferencia o ponteiro
std::cout << ref   << std::endl;  // usa diretamente
```

**Resultado esperado**: os 3 endereços são idênticos. Os 3 valores são idênticos.

## Conceitos-chave para a avaliação

### Ponteiro (pointer)
- Variável que **armazena um endereço de memória**.
- Declarado com `*`: `int *p;`
- Para obter o endereço de uma variável: `&var`
- Para acessar o valor apontado: `*p` (desreferenciação)
- Pode ser `NULL` / `nullptr` (não aponta para nada).
- Pode ser **reassignado** para apontar para outro objeto.

```cpp
int x = 10;
int *p = &x;   // p armazena o endereço de x
*p = 20;       // muda x para 20
```

### Referência (reference)
- Um **alias** (apelido) para outra variável.
- Declarada com `&`: `int &r = x;`
- **Deve ser inicializada** na declaração (não pode ser `NULL`).
- **Não pode ser reassignada** para referenciar outro objeto.
- Usa-se exatamente como a variável original, sem `*`.

```cpp
int x = 10;
int &r = x;   // r É x (mesmo endereço)
r = 20;       // muda x para 20
```

### Diferenças principais

| | Ponteiro | Referência |
|---|---|---|
| Pode ser NULL | Sim | Não |
| Pode ser reassignado | Sim | Não |
| Sintaxe de acesso | `*ptr` ou `ptr->` | direta (como a variável) |
| Endereço | `ptr` (o próprio) | `&ref` |
| Quando usar | Opcional, pode mudar | Sempre válida, não muda |

### Por que o endereço de `ref` é igual ao de `str`?
Porque uma referência **não é um novo objeto**. Ela é apenas outro nome para o mesmo objeto em memória. `&ref` retorna o endereço do objeto original.

### Referência vs Ponteiro para parâmetros de função
```cpp
void porPonteiro(int *p) { *p = 10; }   // precisa de & ao chamar: f(&x)
void porReferencia(int &r) { r = 10; }  // chama normalmente: f(x)
```
Referências são mais seguras e mais limpas para parâmetros de saída.
