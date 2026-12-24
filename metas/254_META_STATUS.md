# Status — Meta 254

## Estado: Em andamento

### PS4

- [x] Implementado e testado `IMUL r, r/m` (`0F AF`) para registrador, memória e endereço RIP-relativo.
- [x] Gerado e compilado o executável PS4. A execução de observação de 30 segundos não registrou exceção.

### PS5

- [x] Implementado e testado `ADD RAX, imm32` com extensão de sinal e flags corretas.
- [x] Implementado e testado `SUB AL, R15B` (`44 28 F8`) observado em `sub_aec730`.
- [x] Gerado e compilado o executável PS5 em sequência, após o PS4.
- [ ] Corrigir a sobrescrita do canário de pilha no retorno de `sub_16afd20`.

O diagnóstico atual mostra o guard global válido (`0x9e3779b97f4a7c00`) e o slot local sobrescrito pelo valor `0xeaf3550`. O suporte às instruções identificadas não eliminou essa falha, então a meta permanece em andamento.

### Validação compartilhada

- [x] CTest 6/6.
- [x] Gate aprovado para PS4 e PS5.
- [x] Push dos documentos e alterações parciais da meta para `origin/main`.
