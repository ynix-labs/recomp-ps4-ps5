# Meta 188 — HLE `setenv` PS4/PS5

## Objetivo
Implementar o `setenv` POSIX e resolver o NID `M4YYbSFfJ8g` nos imports de PS4 e PS5.

## Evidência da medição inicial
- PS4: 170/830 NIDs; `M4YYbSFfJ8g#A#B` pendente.
- PS5: 177/664 NIDs; `M4YYbSFfJ8g#A#B` pendente.
- O catálogo aerolib identifica o NID como `setenv`.
- Cobertura de instruções: PS4 614/627 (97,9266%); PS5 420.290/435.231 (96,5671%).
- `ctest`: 5/5 aprovados.

## Critérios
- Ler `name`, `value` e `overwrite` pela ABI guest, rejeitar nome vazio ou com `=` e respeitar `overwrite=0`.
- Testar criação, não sobrescrita, sobrescrita e entradas inválidas.
- Resolver o NID nos dois perfis, medir coverage e compilar ambos os projetos gerados.

> Meta criada antes das alterações e do próximo push.

## Resultado
- HLE `setenv` lê nome/valor guest, rejeita nome vazio ou com `=`, e implementa `overwrite=0/1` usando o ambiente do processo hospedeiro.
- NID `M4YYbSFfJ8g` resolvido nos dois alvos. PS4: 171/830 NIDs; PS5: 178/664 NIDs.
- Cobertura x86 permanece em 97,9266% (PS4) e 96,5671% (PS5).
- Build principal, `ctest` 5/5 e projetos nativos gerados PS4/PS5 concluídos.
