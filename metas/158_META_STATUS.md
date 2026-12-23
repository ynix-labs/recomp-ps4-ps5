# Status — Meta 158

## Estado: Concluída (100%)

## Checklist
- [x] Confirmar assinatura ABI `_Execute_once(once_flag&, callback, void*)` pelo nome mangled e convenção do callback de uma vez.
- [x] Sincronizar estados running/complete; executar callback registrado com argumentos guest e contexto de saída na pilha guest.
- [x] Testar callback executado uma vez, armazenamento do contexto e repetição sem nova chamada.
- [x] Build completo e `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: NIDs resolvidos subiram de 119/664 para 120/664; cobertura de instruções permaneceu em 95,1132%.
