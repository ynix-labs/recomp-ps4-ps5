# Status — Meta 168

## Estado: Concluída (100%)

## Checklist
- [x] Decodificar `PSHUFB` (`0F 38 00`) e operandos XMM registro/memória.
- [x] Emitir semântica por byte, incluindo seleção dos 4 bits baixos e zero quando o bit 7 do controle está ligado.
- [x] Testes de decode/emissão para formas registro e memória; build e `ctest` 5/5.
- [x] Projeto nativo de PPSA21703 recompilado com sucesso após a mudança.
- [x] Coverage medida: 92,3484% (429.228/464.792), igual ao valor anterior; o relatório atual não discrimina o terceiro byte de `0F 38` e não comprova impacto agregado desta instrução.
