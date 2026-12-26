# Status — Meta 281

## Estado: Concluída (100%)

## Checklist
- [x] Capturar o caminho de alocação: `sub_193020` → `sub_192d00` → `sub_1936d0` → `sub_199610`.
- [x] Implementar `OR r/m32, r32` nos modos base, SIB e RIP-relative; adicionar testes de decode e emissão.
- [x] Compilar e executar o teste direcionado; CTest passou 6/6.
- [x] Medir a cobertura do SELF: 10.637 funções, 613.906 instruções decodificadas (98,923%) e 132/547 NIDs.
- [x] Identificar o próximo bloqueio em `0x19965C`: `ADD RCX, 32` deixa flags antigas para o `JE` seguinte; Meta 282 aberta.
- [x] Atualizar documentação principal e progresso. A nova geração e execução do Limbo seguem na Meta 282.
