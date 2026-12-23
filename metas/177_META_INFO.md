# Meta 177 — Diagnóstico explícito de `_Doraise`

## Objetivo
Resolver o NID libc pendente `tyHd3P7oDrU` (`std::exception::_Doraise() const`) pelo mesmo caminho de diagnóstico de exceções guest de `_Raise`, evitando stubs que silenciem propagação não implementada.

## Medição inicial
- PPSA21703 após Meta 176: 130/664 NIDs resolvidos; 534 pendentes.
- O NID `tyHd3P7oDrU#j#j` aparece entre os imports pendentes.
- O catálogo público `zecoxao/sce_symbols` associa-o a `_ZNKSt9exception8_DoraiseEv`.
- A análise de `N2f485TmJms` mostrou que o destrutor de `std::ios_base::failure` requer layout de objeto guest e representação de `system_error`/string que o runtime não modela. Um no-op não satisfaria a semântica e fica fora desta meta.

## Escopo
1. Registrar `_Doraise` na tabela NID e encaminhá-lo ao diagnóstico explícito de raise já usado por `_Raise`.
2. Testar ambas as resoluções.
3. Rodar build, `ctest`, cobertura PPSA21703 e build do C++ gerado.
