# Status — Meta 153

## Estado: Concluída (100%)

## Checklist
- [x] Decrementar `referenceCount` guest de forma serializada/atômica e rejeitar underflow.
- [x] No zero, despachar destrutor guest pelo `SyncManager` e liberar cabeçalho pertencente ao `HeapAllocator`.
- [x] Testar 2→1→0, argumento nulo, underflow, callback destrutor e liberação.
- [x] Build completo e `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: NIDs resolvidos subiram de 114/664 para 115/664; cobertura de instruções permaneceu em 95,1132%.
