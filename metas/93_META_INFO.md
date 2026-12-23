# Meta 93 — No-op Multi-byte `0F 1F /0` no Lifter

## Objetivo
Decodificar a instrução x86-64 `NOP r/m` (`0F 1F /0`), provável fonte de bytes `0x0F` e `0x1F` no relatório PS5, consumindo corretamente ModRM, SIB e deslocamentos sem alterar estado.

## Escopo
1. Decodificar formas de registrador e memória, prefixos REX e endereços SIB.
2. Emitir no-op C++ sem efeitos colaterais.
3. Adicionar testes para comprimentos ModRM/SIB/disp e validar via `ctest` e cobertura real PS5.
