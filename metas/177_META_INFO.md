# Meta 177 — Diagnosticar libc NID `N2f485TmJms`

## Objetivo
Identificar o primeiro NID libc pendente após a Meta 176, `N2f485TmJms`, e adicionar uma resolução explícita que exponha limitações de destruição de `std::ios_base::failure` sem presumir layout ou semântica guest.

## Medição inicial
- PPSA21703: 130/664 NIDs resolvidos e 534 pendentes.
- Primeiro item pendente listado: `N2f485TmJms#j#j`.
- O catálogo `zecoxao/sce_symbols` associa `N2f485TmJms` a `_ZNSt8ios_base7failureD1Ev` (`std::ios_base::failure::~failure()`).

## Escopo
1. Confirmar o símbolo e analisar o ABI esperado pelo runtime.
2. Registrar um stub diagnóstico seguro se a destruição guest não puder ser reproduzida fielmente.
3. Cobrir a resolução em teste e medir PPSA21703.
