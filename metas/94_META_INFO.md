# Meta 94 — PUSH `FF /6` com Registrador e Endereço SIB

## Objetivo
Completar a forma `push r/m64` (`FF /6`) para registrador e operandos indiretos, usando a análise de `0xFF` como um dos bytes desconhecidos mais frequentes no binário PS5.

## Escopo
1. Decodificar `FF /6` com registrador, endereço base/deslocamento e SIB completo.
2. Emitir o push com a largura de 64 bits e endereço efetivo correto.
3. Adicionar testes para `push rax`, `push [rax+rcx*4+8]` e validar `ctest` e cobertura PS5.
