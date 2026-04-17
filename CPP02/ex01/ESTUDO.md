# CPP02 - ex01: Towards a more useful fixed-point number class

## O que o exercício pede

Expandir a classe `Fixed` com:
- Construtores que aceitam `int` e `float`
- Conversão de volta para `float` e `int`
- Sobrecarga do operador `<<` para imprimir

## O que o código faz

### Conversão int → fixed-point
```cpp
Fixed::Fixed(const int n) : _value(n << _bits) {}
// n << 8  equivale a  n * 256
// Fixed(10) → _value = 2560
```

### Conversão float → fixed-point
```cpp
Fixed::Fixed(const float f) : _value((int)roundf(f * (1 << _bits))) {}
// 42.42f * 256 = 10859.52 → arredonda para 10860
// _value = 10860
```

### De volta para float
```cpp
float Fixed::toFloat() const {
    return (float)_value / (1 << _bits);  // _value / 256
}
```

### De volta para int (trunca a parte fracionária)
```cpp
int Fixed::toInt() const {
    return _value >> _bits;  // _value / 256, descarta fração
}
```

### Operador << (inserção no stream)
```cpp
std::ostream &operator<<(std::ostream &os, const Fixed &f) {
    os << f.toFloat();
    return os;
}
```
Declarado **fora da classe** (função livre), pois o primeiro operando é `std::ostream`, não `Fixed`.

## Conceitos-chave para a avaliação

### Aritmética de ponto fixo com bits
- **_bits = 8** → o número real é representado com 8 bits para a parte fracionária.
- **Multiplicar por 2^8**: `n << 8` (shift left) = `n * 256`.
- **Dividir por 2^8**: `n >> 8` (shift right) = `n / 256` (inteiro).

Exemplo:
```
10 em ponto fixo: 10 * 256 = 2560
2560 / 256.0 = 10.0 (de volta para float)
2560 >> 8   = 10   (de volta para int)
```

### Por que roundf?
A conversão `float → int` trunca. `roundf` arredonda para o inteiro mais próximo, mantendo precisão máxima.

### Shift left/right como multiplicação/divisão por potência de 2
```cpp
x << n  ==  x * (2^n)   // mais rápido que multiplicação
x >> n  ==  x / (2^n)   // inteiro, trunca
```

### Sobrecarga de operador << como função livre
```cpp
// ERRADO (não funciona, primeiro operando seria Fixed):
// Fixed &operator<<(std::ostream &os);

// CORRETO (função livre):
std::ostream &operator<<(std::ostream &os, const Fixed &f) {
    os << f.toFloat();
    return os;
}
```
Retorna `os` por referência para permitir encadeamento: `cout << a << b`.

### Construtores implícitos (conversão)
```cpp
Fixed const b(10);    // chama Fixed(int)
Fixed const c(42.42f); // chama Fixed(float)
```
O compilador seleciona o construtor correto com base no tipo do argumento.
