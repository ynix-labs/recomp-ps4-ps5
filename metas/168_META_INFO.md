# Meta 168 — Lifter para `PSHUFB` (0F 38 00)

## Objetivo
Implementar e testar a instrução SSSE3 `PSHUFB` (`0F 38 00`) no decoder/lifter x86-64, reduzindo uma lacuna observada na coverage real de PPSA21703.

## Medição inicial
- PPSA21703: 464.792 instruções examinadas; 429.228 decodificadas (92,3484%); 35.564 desconhecidas.
- 1.347 bytes desconhecidos seguem o prefixo `0F 38`, atualmente sem suporte no decoder.

## Escopo
1. Decodificar `PSHUFB` com formas XMM registro/memória e semântica de lane de 128 bits.
2. Emitir C++ correspondente e cobrir casos de máscara, bit alto e leitura de memória.
3. Rodar build, 5 suítes e comparar a coverage real de PPSA21703.
