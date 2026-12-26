# Meta 317 — Rastrear destino vtable inválido em `0x73077`

## Objetivo
Identificar por que a vtable usada no salto indireto de `0x73077` fornece `0x511d4c07da562774` e corrigir a causa raiz que impede o Limbo de continuar.

## Evidência inicial
- A Meta 316 adicionou seeds válidas `0x386930` e `0x2e4070`; o runtime passou por `0x2df3c3`.
- A nova execução parou em `Unresolved JmpMemDisp at 0x73077` com `this=0x4f2920`, `vtable=0x4f00a0`, `guest=0x511d4c07da562774`.
- O resumo totalizou sete alvos indiretos não registrados, sem syscall desconhecida. O erro anterior de escrita em `0x7dbe8` não reapareceu devido ao diagnóstico explícito de salto não resolvido da Meta 315.
- Os alvos `0x386c00` e `0x386cc0` também permanecem incompletos no preflight e não devem ser adicionados como seeds sem análise.

## Escopo
Inspecionar os bytes/relocações e o estado de `this=0x4f2920`/`vtable=0x4f00a0` no ELF e no runtime; determinar se há corrupção, inicialização ausente ou semântica de dispatch incorreta. Aplicar uma correção mínima baseada nessa evidência e adicionar teste.

## Critérios de conclusão
- A origem do alvo inválido em `0x73077` foi demonstrada com evidência estática ou dinâmica.
- A correção remove a causa do alvo inválido sem ignorar silenciosamente um salto pendente.
- Testes, CTest, build única e execução medidos; próximo gargalo documentado.
- Cobertura e progresso atualizados e publicados no GitHub; sem afirmar primeiro frame antes de observá-lo.
