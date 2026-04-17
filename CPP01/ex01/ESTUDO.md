# CPP01 - ex01: Moar brainz!

## O que o exercício pede

Criar a função `zombieHorde(int N, std::string name)` que aloca **N zumbis** de uma vez num único `new[]` e retorna o ponteiro para o array.

O ponto principal: alocar múltiplos objetos com `new[]` e liberar com `delete[]`.

## O que o código faz

### zombieHorde.cpp

```cpp
Zombie *zombieHorde(int N, std::string name)
{
    Zombie *horde = new Zombie[N];   // aloca N Zombies no heap de uma vez
    for (int i = 0; i < N; i++)
        horde[i].setName(name);      // define o nome de cada um
    return horde;
}
```

### main.cpp

```cpp
Zombie *horde = zombieHorde(5, "Horde");
for (int i = 0; i < 5; i++)
    horde[i].announce();
delete[] horde;   // libera o array inteiro, chama destrutor de cada elemento
```

### Por que o Zombie tem construtor padrão aqui?
`new Zombie[N]` precisa de um **construtor padrão** (sem argumentos), porque C++ precisa construir cada elemento antes de você poder configurá-los. Por isso `Zombie()` existe e `setName()` é separado.

## Conceitos-chave para a avaliação

### new[] vs new
```cpp
int *arr = new int[10];     // array de 10 ints no heap
Zombie *z = new Zombie();   // um único objeto no heap
```

### delete[] vs delete
```cpp
delete[] arr;   // correto para arrays — chama destrutor de cada elemento
delete arr;     // ERRADO para arrays — comportamento indefinido (undefined behavior)
```
**Regra de ouro**: `new[]` → `delete[]`, `new` → `delete`.

### Por que um único new[] é melhor que N new's?
- Uma única alocação contígua de memória.
- Melhor localidade de cache.
- O enunciado exige explicitamente um único `new[]`.

### Construtor padrão
Um construtor que pode ser chamado sem argumentos:
```cpp
Zombie();         // declarado no .hpp
Zombie::Zombie() {}  // definido no .cpp
```
Necessário para `new Zombie[N]` funcionar, pois C++ precisa inicializar cada elemento.

### Acesso a elementos do array
```cpp
horde[i].announce();      // equivalente a (horde + i)->announce()
```
Ponteiros e arrays em C/C++ são intercambiáveis nesse contexto.
