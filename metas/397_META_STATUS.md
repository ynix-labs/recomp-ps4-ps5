# Status — Meta 397

## Estado: Concluída (100%)

- [x] Capturar destino guest `0x1B9580` na chamada virtual em `0x1B92D0`.
- [x] Validar o destino `0x1B9580` no ELF e a slot `0x502D60` da vtable `0x502D10`.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- CTest: 6/6 aprovados após a Meta 397.
- Cobertura: 10.662 funções, 611.704 instruções, 2.432 desconhecidas.
- Runtime de 30 segundos: destino `0x1B9580` resolvido; o próximo bloqueio é `Unresolved CallMemDisp` em `0x68471`, destino `0x3B980`; zero submits GNM e zero flips.
