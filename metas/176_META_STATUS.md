# Status — Meta 176

## Estado: Concluída (100%)

- [x] NID `DuW5ZqZv-70` identificado no catálogo `aerolib.csv` como `_ZNKSt9exception6_RaiseEv`.
- [x] Resolver registra o símbolo e o stub HLE emite diagnóstico explícito; não finge propagar exceções guest.
- [x] Testes de regressão cobrem a resolução do NID.
- [x] Build concluído.
- [x] `ctest`: 5/5 suítes passaram.
- [x] PPSA21703: 130/664 NIDs resolvidos (antes: 129/664).
- [x] Projeto nativo gerado `VampireSurvivors.exe` compilou.

## Limitação conhecida
Propagação de exceções C++ guest continua sem suporte. O diagnóstico explícito facilita localizar esse caso no runtime.
