# Status — Meta 471

## Estado: Concluída (100%)

- [x] Capturar a falha `CallMemDisp` em `0x195A54` na thread `0x195820`.
- [x] Inspecionar o caller `sub_1959D0` e os argumentos de pilha usados no destino.
- [x] Rastrear a origem até a semáforo com contador inicial acima do máximo e callback nulo.
- [x] Fazer o HLE iniciar semáforo inválida bloqueada, com log explícito, e adicionar regressão.
- [x] Build raiz concluiu e CTest passou 6/6.
- [x] Runtime avançou além de `0x195A54`; novo bloqueio em `0x1A6A61 → 0x1B7DA0`.
- [x] Atualizar documentação e abrir Meta 472 antes da publicação.

## Resultado medido

- O aviso confirma `init=23472496 max=5`; a thread não chama mais a função com ponteiro nulo em `0x195A54`.
- O runtime chega ao alvo indireto de vtable `0x1B7DA0` e encerra com `Unresolved JmpMemDisp at 0x1A6A61`. Nenhuma janela ou primeiro frame foi confirmado.
