# Status — Meta 150

## Estado: Concluída (100%)

## Checklist
- [x] Registrar `_ZSt11_Xbad_allocv` e emitir diagnóstico explícito de falha de alocação guest.
- [x] Retornar erro controlado sem lançar exceção no host; testar stub e NID.
- [x] Build completo e `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: NIDs resolvidos subiram de 111/664 para 112/664; cobertura de instruções permaneceu em 95,1132%.
