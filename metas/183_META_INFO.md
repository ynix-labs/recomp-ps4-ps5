# Meta 183 — Timer Orbis PS4 e MOV byte-immediate PS5

## Objetivos por plataforma

### PS4 — CUSA47783
Adicionar uma fonte monotônica de contador/frequência para os NIDs `sceKernelGetProcessTimeCounter` (`fgxnMeTNUtY`) e `sceKernelGetProcessTimeCounterFrequency` (`BNowx2l588E`). Usar unidades consistentes e validar a relação contador/frequência.

### PS5 — PPSA21703
Decodificar e emitir `MOV r8, imm8` (`B0`–`B7`), incluindo registros altos `AH`–`BH` sem REX e `SPL`–`DIL`/`R8B`–`R15B` com REX.

## Baseline Meta 182
- PS4: 97,8328% de instruções, 163/830 NIDs.
- PS5: 96,1902%, 171/664 NIDs; bytes líderes desconhecidos incluem `0xB0`.
- Build gerado de ambos e 5/5 testes passaram.

## Critérios de conclusão
- Um HLE PS4 de timer monotônico e uma forma PS5 de MOV byte-immediate implementados e testados.
- Medir coverage/NIDs dos dois jogos e recompilar ambos os projetos gerados.
- `ctest` 5/5.

> Criada antes das alterações e do próximo push.

## Resultado Meta 183
- **PS4:** contador monotônico retorna ticks em nanossegundos; frequência retorna `1.000.000.000`. NIDs registrados. Resultado: 614/627 instruções (97,9266%), 165/830 NIDs.
- **PS5:** decoder/emitter suporta `MOV r8, imm8`, AH–BH sem REX e SPL–DIL/R8B–R15B com REX. Resultado: 420.290/435.231 (96,5671%), 173/664 NIDs.
- Build principal e builds nativos PS4/PS5 concluídos; `ctest` passou 5/5.
- Logs de cobertura e builds em `work/PS4/CUSA47783_Vampire_Survivors/` e `work/PS5/PPSA21703_Vampire_Survivors/` (ignorados pelo Git).
