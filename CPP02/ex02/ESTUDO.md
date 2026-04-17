# CPP02 - ex02: Now we're talking

## O que o exercício pede

Completar a classe `Fixed` com todos os operadores:
- **Comparação**: `>`, `<`, `>=`, `<=`, `==`, `!=`
- **Aritmética**: `+`, `-`, `*`, `/`
- **Incremento/Decremento**: `++` (pré e pós), `--` (pré e pós)
- **Funções estáticas**: `min` e `max` (versões `const` e não-`const`)

## O que o código faz

### Operadores de comparação — comparam os valores raw diretamente
```cpp
bool Fixed::operator>(const Fixed &o) const { return _value > o._value; }
// Correto porque ambos têm o mesmo fator de escala (2^8)
```

### Operadores aritméticos

**Adição e subtração** — direto nos raw values:
```cpp
Fixed Fixed::operator+(const Fixed &o) const {
    Fixed r;
    r._value = _value + o._value;  // (a*256) + (b*256) = (a+b)*256 ✓
    return r;
}
```

**Multiplicação** — precisa de ajuste de escala:
```cpp
Fixed Fixed::operator*(const Fixed &o) const {
    Fixed r;
    r._value = (int)(((long long)_value * o._value) >> _bits);
    // (a*256) * (b*256) = a*b*65536
    // >> 8 → a*b*256 (volta à escala correta)
    return r;
}
```

**Divisão** — precisa de ajuste de escala:
```cpp
Fixed Fixed::operator/(const Fixed &o) const {
    Fixed r;
    r._value = (int)(((long long)_value << _bits) / o._value);
    // (a*256 << 8) / (b*256) = (a*65536) / (b*256) = (a/b)*256 ✓
    return r;
}
```

### Incremento/Decremento

**Pré-incremento** (incrementa e retorna o novo valor):
```cpp
Fixed &Fixed::operator++() { _value++; return *this; }
```

**Pós-incremento** (retorna o valor antigo, depois incrementa):
```cpp
Fixed Fixed::operator++(int) {  // int é um "dummy parameter" para diferenciar
    Fixed tmp(*this);
    _value++;
    return tmp;  // retorna cópia antes do incremento
}
```

O menor incremento possível é `1/_value` = `1/256 ≈ 0.00390625` (o menor representável no ponto fixo com 8 bits).

### Funções min/max estáticas (4 versões)
```cpp
Fixed       &Fixed::min(Fixed &a, Fixed &b)             { return a < b ? a : b; }
const Fixed &Fixed::min(const Fixed &a, const Fixed &b) { return a < b ? a : b; }
```
Duas versões para cada: uma para objetos mutáveis, outra para `const`. Sem isso, não seria possível chamar `min` com objetos `const`.

## Conceitos-chave para a avaliação

### Por que long long na multiplicação?
`int * int` pode causar overflow (transbordar 32 bits). `long long` tem 64 bits, suficiente para o produto antes do shift.

### Diferença pré vs pós-incremento
```cpp
Fixed a(1.0f);
std::cout << ++a;  // pré: incrementa ANTES de usar (imprime 1.00390625)
std::cout << a++;  // pós: usa ANTES de incrementar (imprime o valor atual, depois incrementa)
```

### O parâmetro `int` no pós-incremento
```cpp
Fixed operator++(int);  // pós (int dummy não é usado, apenas identifica)
Fixed &operator++();    // pré
```
É uma convenção da linguagem para diferenciar os dois.

### Overloading de funções const vs não-const
```cpp
static Fixed       &min(Fixed &a, Fixed &b);            // para não-const
static const Fixed &min(const Fixed &a, const Fixed &b); // para const
```
Quando ambas existem, o compilador seleciona a versão `const` automaticamente para objetos `const`.

### Por que retornar por valor nos operadores aritméticos?
```cpp
Fixed operator+(const Fixed &o) const;  // retorna novo objeto
```
O resultado de `a + b` é um **novo** valor temporário, não `a` nem `b`. Retornar referência aqui causaria undefined behavior (retornaria referência para variável local destruída).

### Por que retornar por referência no pré-incremento?
```cpp
Fixed &operator++();
```
O pré-incremento modifica o próprio objeto e retorna ele mesmo — seguro retornar referência para `*this`.
