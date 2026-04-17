# CPP01 - ex04: Sed is for losers

## O que o exercício pede

Programa que recebe 3 argumentos: `<filename> <s1> <s2>`. Lê o arquivo, **substitui todas as ocorrências de `s1` por `s2`**, e escreve o resultado num novo arquivo `<filename>.replace`.

Restrições importantes:
- **Não usar `std::string::replace`** — implementar manualmente com `find` + `substr`.
- `s1` não pode ser vazio.
- Usar `std::ifstream` e `std::ofstream` para I/O de arquivo.

## O que o código faz

```cpp
std::ifstream in(filename.c_str());   // abre para leitura
std::ofstream out((filename + ".replace").c_str());  // cria arquivo de saída
```

Para cada linha lida com `std::getline`:
```cpp
size_t pos = 0, found;
while ((found = line.find(s1, pos)) != std::string::npos)
{
    result += line.substr(pos, found - pos);  // tudo antes da ocorrência
    result += s2;                              // substitui por s2
    pos = found + s1.length();                // avança após o s1
}
result += line.substr(pos);  // resto da linha após a última ocorrência
```

Este loop manual **substitui todas as ocorrências** sem usar `std::string::replace`.

A quebra de linha é tratada separadamente:
```cpp
out << result;
if (!in.eof())
    out << "\n";
```

## Conceitos-chave para a avaliação

### std::ifstream e std::ofstream
```cpp
#include <fstream>

std::ifstream in("arquivo.txt");    // leitura
std::ofstream out("saida.txt");     // escrita (cria ou sobrescreve)

if (!in.is_open()) { /* erro */ }
```
- `in.eof()` — chegou ao fim do arquivo?
- `std::getline(in, line)` — lê uma linha (sem o `\n`).

### std::string::find
```cpp
size_t pos = str.find("alvo", inicio);
```
- Retorna a posição da primeira ocorrência de "alvo" a partir de `inicio`.
- Retorna `std::string::npos` se não encontrar.
- `npos` é um valor especial (`size_t(-1)`, o maior valor possível).

### std::string::substr
```cpp
str.substr(pos, len);  // substring a partir de pos com len caracteres
str.substr(pos);       // do pos até o final
```

### Por que não usar std::string::replace?
O enunciado proíbe para forçar o entendimento de `find` + `substr`. Na prática, `std::string::replace` faz a mesma coisa mais facilmente.

### Tratamento de erros
```cpp
if (argc != 4) { /* uso incorreto */ }
if (s1.empty()) { /* s1 vazio é inválido */ }
if (!in.is_open()) { /* arquivo não encontrado */ }
```
Sempre verificar se o arquivo abriu antes de usar.

### Por que `.c_str()`?
Em C++ antigo (antes do C++11), `std::ifstream` e `std::ofstream` só aceitavam `const char*` no construtor, não `std::string`. `.c_str()` converte a string C++ para C-string.

### Tratamento de newlines
`std::getline` remove o `\n` ao ler. Para reproduzir o arquivo corretamente, o `\n` deve ser reescrito depois de cada linha — exceto na última (por isso a checagem de `!in.eof()`).
