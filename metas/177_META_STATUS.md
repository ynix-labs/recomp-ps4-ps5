# Status — Meta 177

## Estado: Concluída (100%)

- [x] Confirmado o NID `tyHd3P7oDrU` como `_ZNKSt9exception8_DoraiseEv` pelo catálogo público `aerolib.csv`.
- [x] Resolvido pelo stub diagnóstico compartilhado com `_Raise`; o runtime registra erro explícito porque não propaga exceções guest.
- [x] Teste de regressão verifica nome mangled e destino HLE dos dois NIDs (`DuW5ZqZv-70` e `tyHd3P7oDrU`).
- [x] Build concluído; `ctest`: 5/5.
- [x] PPSA21703: 131/664 NIDs resolvidos (antes: 130/664).
- [x] Projeto gerado compilou como `work/ps5_vampire/VampireSurvivors.exe`.

## Limitação conhecida
A propagação de exceções guest continua sem implementação. Ambos os NIDs agora levam a um diagnóstico explícito, sem simular a semântica de unwinding.
