# Meta 128 — HLEs atômicos load/store/exchange de 32 bits

## Objetivo
Resolver imports libc ativos de `_Atomic_load_4` (`cjZEuzHkgng`), `_Atomic_store_4` (`HMRMLOwOFIQ`) e `_Atomic_exchange_4` (`-EgDt569OVo`).

## Escopo
1. Implementar operações atômicas em memória guest com retorno conforme operação.
2. Mapear NIDs e testar leitura, escrita, troca e ordem concorrente serializada.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
