# CPP00 - ex02: The Job Of Your Dreams

## O que o exercício pede

Dado o `Account.hpp` (fornecido pelo enunciado, não pode ser modificado) e um arquivo de log de referência, você deve implementar `Account.cpp` de forma que a saída do programa (ignorando o timestamp) bata com o log esperado.

O programa testa operações bancárias: criar contas, depositar, sacar, e exibir status global e individual.

## O que o código faz

### Membros estáticos — contador global
```cpp
int Account::_nbAccounts    = 0;  // total de contas criadas
int Account::_totalAmount   = 0;  // soma de todos os saldos
int Account::_nbDeposits    = 0;  // total de depósitos feitos
int Account::_nbWithdrawals = 0;  // total de saques feitos
```
Esses valores são **compartilhados entre todas as instâncias**.

### Construtor
```cpp
Account::Account(int initial_deposit) : _amount(initial_deposit), ...
{
    _accountIndex = _nbAccounts++;  // pega o índice atual, depois incrementa
    _totalAmount += initial_deposit;
    _displayTimestamp();
    // imprime: index:X;amount:Y;created
}
```

### Destrutor
Imprime timestamp + `index:X;amount:Y;closed`. Chamado automaticamente quando o objeto é destruído.

### makeDeposit / makeWithdrawal
- **makeDeposit**: sempre aceita. Atualiza `_amount`, `_totalAmount`, `_depositCount`, `_nbDeposits`.
- **makeWithdrawal**: recusa se `withdrawal > _amount` (imprime "withdrawal:refused"). Senão, desconta.

### _displayTimestamp
Usa `std::time` + `std::localtime` para imprimir a data/hora no formato `[YYYYMMDD_HHMMSS]`.

## Conceitos-chave para a avaliação

### Membros estáticos (static members)
- Um membro `static` pertence à **classe**, não a uma instância específica.
- Deve ser **definido fora da classe** (no `.cpp`):
  ```cpp
  int Account::_nbAccounts = 0;
  ```
- Pode ser chamado sem objeto: `Account::getNbAccounts()`.
- Todas as instâncias compartilham o mesmo valor.

### Lista de inicialização do construtor
```cpp
Account::Account(int dep) : _amount(dep), _depositCount(0), _withdrawalCount(0)
```
Inicializa membros **antes** do corpo do construtor. Mais eficiente que atribuir dentro do corpo. **Obrigatório** para membros `const` e referências.

### Destrutor
- Declarado como `~NomeDaClasse()`.
- Chamado automaticamente quando o objeto sai de escopo (stack) ou quando `delete` é chamado (heap).
- Importante para liberar recursos (memória, arquivos, etc.).

### const em métodos
```cpp
int checkAmount() const;
```
O sufixo `const` garante que o método **não modifica** o objeto. Pode ser chamado em instâncias `const`.

### Typedef
```cpp
typedef Account t;
```
Cria um alias de tipo. `Account::t` é equivalente a `Account`. Raramente usado assim, mas o enunciado exige no header.

### Por que o construtor padrão está em private?
```cpp
private:
    Account();
```
Impede que contas sejam criadas sem depósito inicial. Tentar `Account a;` causaria erro de compilação.
