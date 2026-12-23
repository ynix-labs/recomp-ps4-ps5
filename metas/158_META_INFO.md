# Meta 158 — `std::_Execute_once` do PS5

## Objetivo
Resolver o import PS5 `_ZSt13_Execute_onceRSt9once_flagPFiPvS1_PS1_ES1_` (NID `DiGVep5yB5w`) implementando inicialização única com callback guest registrado.

## Escopo
1. Preservar estado da `once_flag` guest entre chamadas e sincronizar concorrência.
2. Despachar callback pelo registro de funções guest com os argumentos ABI corretos.
3. Testar chamada única e repetida; build, `ctest` e cobertura PS5.
