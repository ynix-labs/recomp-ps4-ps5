# Meta 471 — Diagnosticar CallMemDisp em `0x195A54`

## Objetivo

Identificar e resolver a chamada indireta não registrada em `0x195A54` na thread iniciada em `0x195820`, usando a origem do destino e o estado da vtable observados no runtime.

## Medição

- Após a Meta 470, `sceGnmIsUserPaEnabled` está mapeada e a execução passa pela importação.
- O runtime informa `Unresolved CallMemDisp at 0x195A54` na thread `0x195820`.
- O destino inválido observado é `0x312E6F73`; `this=0`, vtable observada `0x1E55FD0` e outras instâncias na faixa `0x1E55FD0–0x1EA9FD0`.
- Em `sub_1959D0`, a chamada em `0x195A54` lê o destino de `[RBP-0x50]`; antes dela, valores vêm de `[RBP-0x48]` e `[RBP-0x40]`.

## Critérios

- Rastrear quem cria/publica o objeto e por que o slot local contém `0x312E6F73`.
- Corrigir a origem do ponteiro ou registrar o destino correto sem mascarar o erro.
- Adicionar teste de regressão; CTest 6/6, build canônica e runtime além de `0x195A54`.
- Atualizar docs e publicar antes da próxima meta.

## Resultado

- A causa estava no contador inicial inválido da semáforo criada em `sub_195500`: `init=0x165E950` com `max=5` fazia os workers prosseguirem com callback nulo.
- O HLE agora inicia semáforos com contador fora de `0..max` bloqueados e registra diagnóstico explícito.
- A execução de 20 s ultrapassou `0x195A54`; o próximo bloqueio observado é `Unresolved JmpMemDisp` em `0x1A6A61`, com alvo de vtable `0x1B7DA0`.
- Build raiz concluiu e CTest passou 6/6. O runtime ainda encerra sem janela/primeiro frame.
