# CPP01 - ex00: BraiiiiiiinnnzzzZ

## O que o exercício pede

Criar uma classe `Zombie` com um método `announce()`. Implementar duas funções:
- `newZombie(name)` — cria um zumbi **no heap** e retorna o ponteiro.
- `randomChump(name)` — cria um zumbi **na stack** e anuncia.

O exercício demonstra a diferença entre alocação na **stack** vs **heap**.

## O que o código faz

### Zombie.cpp

```cpp
Zombie::Zombie(std::string name) : _name(name) {}

Zombie::~Zombie() {
    std::cout << _name << " destroyed" << std::endl;
}

void Zombie::announce() const {
    std::cout << _name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}

Zombie *newZombie(std::string name) {
    return new Zombie(name);  // heap — você é responsável por deletar
}

void randomChump(std::string name) {
    Zombie z(name);  // stack — destruído automaticamente ao final da função
    z.announce();
}
```

### main.cpp

```cpp
Zombie *heap = newZombie("HeapZombie");
heap->announce();
delete heap;       // necessário! senão memory leak

randomChump("StackZombie");  // z criado e destruído automaticamente
```

## Conceitos-chave para a avaliação

### Stack vs Heap

| | Stack | Heap |
|---|---|---|
| Alocação | Automática | Manual (`new`) |
| Liberação | Automática (sai de escopo) | Manual (`delete`) |
| Velocidade | Mais rápido | Mais lento |
| Tamanho | Limitado | Limitado pela RAM |
| Uso em C++ | Objetos locais | Objetos de vida longa / polimorfismo |

### new e delete
```cpp
Zombie *z = new Zombie("nome");  // aloca no heap, chama construtor
delete z;                         // chama destrutor, libera memória
```
Esquecer o `delete` = **memory leak** (vazamento de memória).

### Por que o destrutor imprime?
Para demonstrar **quando** o objeto é destruído:
- `HeapZombie` só é destruído quando `delete heap` é chamado.
- `StackZombie` é destruído ao final de `randomChump()`, antes de voltar ao `main`.

### Quando usar heap?
- Quando o objeto precisa sobreviver além do escopo da função que o criou.
- Quando o tamanho não é conhecido em tempo de compilação.
- Quando se trabalha com **polimorfismo** (ponteiros para classe base).

### Sintaxe de acesso
- Stack: `z.announce()` (operador ponto)
- Heap: `ptr->announce()` (operador seta, equivalente a `(*ptr).announce()`)
