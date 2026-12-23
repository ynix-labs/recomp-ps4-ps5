# Meta 172 — Lifter para `TEST r/m8, r8` (`84 /r`)

## Objetivo
Implementar as formas de registro e memória do `TEST r/m8, r8`, identificado entre as maiores lacunas restantes em PPSA21703.

## Medição inicial
- Coverage PPSA21703 após Meta 171: 23.075 instruções desconhecidas de 448.171 examinadas (94,8513%).
- Opcode desconhecido `0x84`: 1.271 ocorrências.

## Escopo
1. Decodificar ModRM para registro, base+disp e RIP-relative.
2. Emitir operação AND de 8 bits sem gravar resultado, atualizando ZF/SF/PF e limpando CF/OF.
3. Testar formas e flags emitidas, rodar build/ctest e comparar PPSA21703.
