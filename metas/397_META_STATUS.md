# Status — Meta 397

## Estado: Em andamento

- [x] Capturar destino guest `0x1B9580` na chamada virtual em `0x1B92D0`.
- [ ] Validar o destino e a slot de vtable `0x502D10` no ELF.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- CTest: 6/6 aprovados após a Meta 396.
- Cobertura: 10.662 funções, 611.704 instruções, 2.432 desconhecidas.
- Runtime de 30 segundos: um alvo vtable não registrado; zero submits GNM e zero flips.
