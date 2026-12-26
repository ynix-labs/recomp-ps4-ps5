# Status — Meta 319

## Estado: Concluída (100%)

## Checklist
- [x] Semear e emitir `0x2fb60`.
- [x] Emitir o salto virtual de `0x2fb67` com falha explícita se o destino não estiver registrado.
- [x] Confirmar que a execução passa por esse método e avança até o novo bloqueio `0x2d0c7` → `0x30720`.
- [x] CTest passou 6/6; a build única canônica do Limbo terminou com código 0.
- [x] Registrar o novo gargalo na Meta 320 e atualizar a documentação.

## Evidência da execução
A execução de 26/12/2026, após semear `0x2fb60`, passou pelo salto em `0x2fb67` e parou em `Unresolved CallMemDisp at 0x2D0C7`, alvo `0x30720`. Resumo: HLE=509, zero syscalls desconhecidas e um alvo indireto não registrado. Ainda sem primeiro frame.
