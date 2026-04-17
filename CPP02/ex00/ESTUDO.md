# CPP02 - ex00: My first class in Orthodox Canonical Form

## O que o exercício pede

Criar a classe `Fixed` que representa um número de ponto fixo com 8 bits fracionários. Neste exercício, a classe é mínima — apenas a **Forma Canônica Ortodoxa** com `getRawBits` e `setRawBits`.

## O que é a Forma Canônica Ortodoxa (OCF)?

Uma classe em OCF tem obrigatoriamente **4 funções especiais**:

1. **Construtor padrão** — inicializa com valores default
2. **Construtor de cópia** — cria uma cópia a partir de outro objeto
3. **Operador de atribuição por cópia** — copia de um objeto existente
4. **Destrutor** — limpa recursos ao destruir

```cpp
Fixed();                             // 1. Construtor padrão
Fixed(const Fixed &other);           // 2. Construtor de cópia
Fixed &operator=(const Fixed &other); // 3. Operador de atribuição
~Fixed();                            // 4. Destrutor
```

## O que o código faz

```cpp
Fixed::Fixed() : _value(0) {
    std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const Fixed &other) : _value(other._value) {
    std::cout << "Copy constructor called" << std::endl;
}

Fixed &Fixed::operator=(const Fixed &other) {
    std::cout << "Copy assignment operator called" << std::endl;
    if (this != &other)       // auto-atribuição: a = a (protege contra isso)
        _value = other._value;
    return *this;
}

Fixed::~Fixed() {
    std::cout << "Destructor called" << std::endl;
}
```

### Membros
```cpp
int               _value;        // valor interno em ponto fixo (raw)
static const int  _bits = 8;     // 8 bits fracionários (fator 2^8 = 256)
```

## Conceitos-chave para a avaliação

### Por que a Forma Canônica?
Se uma classe gerencia recursos (memória, arquivos, etc.), o compilador não sabe como copiar corretamente. Definir as 4 funções garante comportamento correto.

### Construtor de cópia vs operador de atribuição
```cpp
Fixed b(a);   // construtor de cópia (objeto ainda não existe)
Fixed c;
c = b;        // operador de atribuição (objeto c já existe)
```

### Auto-atribuição
```cpp
if (this != &other)  // evita a = a destruir o valor antes de copiar
```
Crítico quando há gerenciamento de memória dinâmica.

### return *this
O operador `=` retorna referência para `*this` para permitir encadeamento:
```cpp
a = b = c;   // equivalente a: a = (b = c)
```

### Ponto fixo (fixed-point)
Representa números racionais sem usar `float`. O número real é `_value / 2^8 = _value / 256`.
- `_value = 256` representa `1.0`
- `_value = 128` representa `0.5`
- `_value = 0`   representa `0.0`

Neste ex00, apenas trabalhamos com o valor raw (inteiro interno).

### static const int _bits = 8
Constante de classe — compartilhada por todas as instâncias, definida em tempo de compilação. Pode ser inicializada diretamente no header por ser `static const int`.
