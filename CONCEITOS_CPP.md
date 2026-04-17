# Conceitos-Chave de C++ — Guia Geral de Estudo

---

## 1. Namespace e std::

Em C, funções como `printf` são globais. Em C++, a biblioteca padrão vive no **namespace `std`**.

```cpp
std::cout << "ola" << std::endl;  // saída padrão
std::cin >> x;                     // entrada padrão
std::string s = "texto";           // string C++
```

Nunca usar `using namespace std;` nos projetos da 42 — o enunciado proíbe.

---

## 2. std::string vs char*

```cpp
// C (char array)
char s[] = "ola";

// C++ (string objeto)
std::string s = "ola";
s.length();           // tamanho
s.find("a");          // busca, retorna std::string::npos se não achar
s.substr(pos, len);   // substring
s.empty();            // verifica se está vazia
```

`std::string::npos` é o valor retornado por `find` quando não encontra — equivale a `(size_t)-1`, o maior valor de `size_t`.

---

## 3. Entrada e Saída

```cpp
#include <iostream>

std::cout << "valor: " << x << std::endl;   // saída
std::cerr << "erro: " << msg << std::endl;  // saída de erro

std::string linha;
std::getline(std::cin, linha);  // lê linha inteira (com espaços)

int n;
std::cin >> n;  // lê até whitespace
```

**Problema comum**: `cin >> x` deixa `\n` no buffer. Se depois vier `getline`, ele vai ler a linha vazia. Solução: usar `getline` consistentemente.

---

## 4. Classes — Fundamentos

```cpp
class MinhaClasse {
public:    // acessível por todos
    MinhaClasse();   // construtor
    ~MinhaClasse();  // destrutor
    void metodo();

protected: // acessível pela classe e subclasses
    int _valorProtegido;

private:   // acessível só pela classe
    int _valor;
};
```

**struct vs class**: diferença é apenas o acesso padrão. `struct` = `public` por padrão. `class` = `private` por padrão.

### Header Guards
```cpp
#ifndef MINHACLASSE_HPP
#define MINHACLASSE_HPP
// conteúdo do header
#endif
```
Evita inclusão múltipla do mesmo header, que causaria erros de redefinição.

---

## 5. Forma Canônica Ortodoxa (OCF)

Toda classe deve ter as 4 funções especiais:

```cpp
class Foo {
public:
    Foo();                          // 1. Construtor padrão
    Foo(const Foo &other);          // 2. Construtor de cópia
    Foo &operator=(const Foo &other); // 3. Operador de atribuição
    ~Foo();                         // 4. Destrutor
};
```

### Implementação correta do operador de atribuição
```cpp
Foo &Foo::operator=(const Foo &other) {
    if (this != &other)   // protege contra auto-atribuição: a = a
        _valor = other._valor;
    return *this;         // permite encadeamento: a = b = c
}
```

### Lista de inicialização do construtor
```cpp
// PREFERÍVEL (inicializa antes do corpo)
Foo::Foo(int x) : _valor(x), _nome("padrao") {}

// MENOS EFICIENTE (atribui no corpo, membros já foram default-construídos)
Foo::Foo(int x) { _valor = x; }
```

Obrigatória para: membros `const`, membros que são referências, e chamar construtores da classe base.

---

## 6. Membros Estáticos (static)

Um membro `static` pertence à **classe**, não a instâncias individuais.

```cpp
// .hpp
class Conta {
    static int _totalContas;   // declaração
public:
    static int getTotalContas();
};

// .cpp — DEVE ser definido fora da classe
int Conta::_totalContas = 0;
```

- Todas as instâncias compartilham o mesmo valor.
- Pode ser acessado sem objeto: `Conta::getTotalContas()`.
- `static const int` pode ser inicializado diretamente no header.

---

## 7. const

```cpp
const int x = 5;              // variável constante
void metodo() const;           // método não modifica o objeto
const std::string &getType();  // retorna referência constante (sem cópia)
```

Um método `const` pode ser chamado em objetos `const`. Se não for `const`, o compilador recusa:
```cpp
const Foo f;
f.metodo();   // só funciona se metodo() for const
```

---

## 8. Ponteiros

Variável que armazena um **endereço de memória**.

```cpp
int x = 10;
int *p = &x;   // p armazena o endereço de x
*p = 20;       // desreferencia: muda x para 20
p = nullptr;   // ponteiro nulo (C++11) ou NULL (C)
```

### Operadores
- `&var` — obtém o endereço de `var`
- `*p` — acessa o valor no endereço apontado por `p`
- `p->membro` — equivale a `(*p).membro`

### Ponteiro para função membro
```cpp
void (Classe::*ptr)() = &Classe::metodo;
Classe obj;
(obj.*ptr)();         // via objeto
Classe *p = &obj;
(p->*ptr)();          // via ponteiro para objeto
```

---

## 9. Referências

Um **alias** (apelido) para outra variável — não é um novo objeto.

```cpp
int x = 10;
int &r = x;   // r é x (mesmo endereço)
r = 20;       // muda x para 20

std::cout << &x << std::endl;  // mesmo endereço
std::cout << &r << std::endl;  // mesmo endereço
```

### Diferenças: Ponteiro vs Referência

| | Ponteiro | Referência |
|---|---|---|
| Pode ser NULL | Sim | Não |
| Pode ser reassignado | Sim | Não |
| Sintaxe de acesso | `*ptr` / `ptr->` | direta |
| Deve ser inicializado | Não (pode ficar NULL) | Sim (na declaração) |

### Quando usar cada um
- **Referência**: parâmetro sempre válido, sem intenção de reassignar.
- **Ponteiro**: pode ser NULL, pode mudar para onde aponta, arrays dinâmicos.

---

## 10. Alocação Dinâmica de Memória

```cpp
// Alocar
int *p   = new int(42);        // um int no heap
int *arr = new int[10];        // array de 10 ints
Foo *obj = new Foo("nome");    // objeto no heap

// Liberar (OBRIGATÓRIO)
delete p;       // libera um objeto — chama destrutor
delete[] arr;   // libera array — chama destrutor de cada elemento
```

**Regra de ouro**: `new` → `delete`, `new[]` → `delete[]`.

Esquecer = **memory leak** (memória nunca devolvida ao sistema).

### Stack vs Heap

| | Stack | Heap |
|---|---|---|
| Alocação | Automática | Manual (`new`) |
| Liberação | Automática (sai de escopo) | Manual (`delete`) |
| Ciclo de vida | Limitado ao escopo | Controlado pelo programador |
| Uso | Objetos locais | Objetos de longa duração, polimorfismo |

---

## 11. Herança

```cpp
class Base {
public:
    Base(std::string nome);
    virtual ~Base();
    virtual void acao();
protected:
    std::string _nome;
};

class Derivada : public Base {
public:
    Derivada(std::string nome) : Base(nome) {}  // chama construtor da base
    void acao() override;  // sobrescreve
    void exclusivo();      // método novo
};
```

### Tipos de herança
- `public` — a interface da base fica acessível na derivada (mais comum).
- `protected` — interface da base vira protected na derivada.
- `private` — interface da base vira private na derivada.

### Ordem de construção e destruição
```
Construção:   Base primeiro → Derivada depois
Destruição:   Derivada primeiro → Base depois  (automático)
```

### OCF na subclasse
```cpp
// Construtor de cópia chama o da base
Derivada::Derivada(const Derivada &o) : Base(o) { ... }

// Operador de atribuição chama o da base
Derivada &Derivada::operator=(const Derivada &o) {
    if (this != &o) {
        Base::operator=(o);  // copia atributos da base
        // copia atributos próprios
    }
    return *this;
}
```

---

## 12. Polimorfismo e virtual

### Sem virtual — comportamento "errado"
```cpp
Base *p = new Derivada();
p->acao();  // chama Base::acao (tipo estático do ponteiro)
```

### Com virtual — polimorfismo real
```cpp
// Base
virtual void acao();

// Derivada
void acao() override;

// Runtime
Base *p = new Derivada();
p->acao();  // chama Derivada::acao (tipo dinâmico do objeto) ✓
```

O compilador cria uma **vtable** por classe com `virtual`. Cada objeto tem um ponteiro oculto para a vtable da sua classe real. Em runtime, o método correto é encontrado pela vtable.

### Destrutor virtual — OBRIGATÓRIO
```cpp
class Base {
    virtual ~Base();  // sem isso: delete de ponteiro Base* para objeto Derivada só chama ~Base → leak/UB
};
```

**Regra**: qualquer classe com métodos `virtual` DEVE ter destrutor `virtual`.

### override (C++11)
```cpp
void acao() override;  // compilador verifica que a base tem virtual acao()
```
Protege contra erros de digitação que criam um método novo ao invés de sobrescrever.

---

## 13. Classe Abstrata e Função Puramente Virtual

```cpp
class Animal {
public:
    virtual ~Animal() {}
    virtual void makeSound() const = 0;  // puramente virtual → classe abstrata
    std::string getType() const;
};
```

- **Não pode ser instanciada**: `Animal a;` → erro de compilação.
- Subclasses **devem** implementar `makeSound`, senão também viram abstratas.
- Define um **contrato** que todas as subclasses cumprem.

```cpp
// Funciona (ponteiro para abstrata)
Animal *a = new Dog();
a->makeSound();  // Woof!
delete a;
```

---

## 14. Deep Copy vs Shallow Copy

### Shallow copy (padrão do compilador)
```cpp
class Foo { int *_data; };

Foo a, b;
b = a;  // _data de b aponta para o MESMO objeto que _data de a
// delete a → _data de b apira para memória liberada → crash
```

### Deep copy (o que você precisa implementar)
```cpp
Foo::Foo(const Foo &o) {
    _data = new int(*o._data);  // cria novo objeto, copia conteúdo
}

Foo &Foo::operator=(const Foo &o) {
    if (this != &o) {
        delete _data;            // libera o antigo
        _data = new int(*o._data);  // aloca novo, copia conteúdo
    }
    return *this;
}

Foo::~Foo() { delete _data; }  // libera corretamente
```

### Regra dos 3 (Rule of Three)
Se precisar de **qualquer um** dos três, precisa dos três:
1. Destrutor customizado
2. Construtor de cópia customizado
3. Operador de atribuição customizado

---

## 15. Sobrecarga de Operadores

```cpp
// Operador de comparação (membro)
bool operator>(const Fixed &o) const { return _value > o._value; }

// Operador aritmético (membro, retorna novo objeto)
Fixed operator+(const Fixed &o) const {
    Fixed r;
    r._value = _value + o._value;
    return r;  // por valor (não referência — evita retornar local destruída)
}

// Pré-incremento (retorna referência ao próprio objeto)
Fixed &operator++() { _value++; return *this; }

// Pós-incremento (retorna cópia do estado anterior)
Fixed operator++(int) {  // int dummy identifica o pós
    Fixed tmp(*this);
    _value++;
    return tmp;
}

// Operador << (função livre — primeiro operando é ostream)
std::ostream &operator<<(std::ostream &os, const Fixed &f) {
    os << f.toFloat();
    return os;  // permite: cout << a << b
}
```

---

## 16. Ponto Fixo (Fixed-Point)

Representa números racionais sem `float`, usando um inteiro com fator de escala.

Com `_bits = 8`, o fator é `2^8 = 256`:
- `_value = 256` → representa `1.0`
- `_value = 128` → representa `0.5`

```cpp
// int → fixed
_value = n << _bits;         // n * 256

// float → fixed
_value = (int)roundf(f * (1 << _bits));  // f * 256, arredondado

// fixed → float
return (float)_value / (1 << _bits);     // _value / 256

// fixed → int (trunca fração)
return _value >> _bits;                  // _value / 256 (inteiro)
```

**Multiplicação** precisa de ajuste de escala:
```cpp
r._value = (int)(((long long)_value * o._value) >> _bits);
// (a*256)*(b*256) = a*b*65536 → >>8 → a*b*256
```

---

## 17. Arquivo I/O

```cpp
#include <fstream>

std::ifstream in("arquivo.txt");   // leitura
std::ofstream out("saida.txt");    // escrita

if (!in.is_open()) { /* erro */ }

std::string linha;
while (std::getline(in, linha)) {
    // processa cada linha
    out << linha << "\n";
}
```

---

## 18. Formatação de Saída (iomanip)

```cpp
#include <iomanip>

std::cout << std::setw(10) << "texto";   // largura mínima 10 (alinha à direita)
std::cout << std::setfill('0') << std::setw(2) << 5;  // "05"
```

---

## 19. Tabela Resumo — O que cada CPP ensina

| Módulo | Conceito Principal |
|---|---|
| CPP00 | Namespaces, classes básicas, OCF, static members |
| CPP01 | Stack vs Heap, new/delete, ponteiros, referências, file I/O, ponteiros de função membro |
| CPP02 | OCF completa, sobrecarga de operadores, ponto fixo |
| CPP03 | Herança, protected, cadeia construtor/destrutor |
| CPP04 | Polimorfismo, virtual, destrutor virtual, classes abstratas, deep copy |

---

## 20. Erros Comuns na Avaliação

| Erro | Consequência | Solução |
|---|---|---|
| `new[]` + `delete` (sem []) | Undefined behavior, crash | Sempre `delete[]` para arrays |
| Sem destrutor `virtual` | Destrutor da derivada não chamado | `virtual ~Base()` em toda base polimórfica |
| Shallow copy com ponteiro membro | Double-free ou acesso inválido | Implementar deep copy (Rule of Three) |
| Sem `if (this != &other)` no operador= | Auto-atribuição libera dado antes de copiar | Sempre checar auto-atribuição |
| Retornar referência para variável local | Dangling reference (undefined behavior) | Retornar por valor |
| Esquecer `return *this` no operador= | Não permite encadeamento `a = b = c` | Sempre `return *this` |
| Método não-const chamado em objeto const | Erro de compilação | Marcar o método como `const` |
| Não chamar construtor da base na lista de init | Base usa construtor padrão (pode não existir) | `: Base(args)` na lista de inicialização |
