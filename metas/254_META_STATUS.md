# Status — Meta 254

## Estado: Em andamento

### PS4

- [ ] Implementar e testar `IMUL r, r/m` (`0F AF`) para operandos em registrador e memória.
- [ ] Gerar, compilar e executar o PS4 em validação isolada.

### PS5

- [ ] Implementar e testar `ADD RAX, imm32` com prefixo `REX.W` no endereço observado `0x16afe8f`.
- [ ] Gerar, compilar e executar o PS5 em validação isolada.
- [ ] Verificar se a verificação de canário de pilha continua falhando e atualizar o diagnóstico.

### Validação compartilhada

- [ ] CTest 6/6.
- [ ] Gate aprovado para PS4 e PS5.
- [ ] Push dos documentos e alterações da meta para `origin/main`.
