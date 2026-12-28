# Status — Meta 413

## Estado: Concluída (100%)

- [x] Capturar o destino `0x2140B7` no `JmpReg` em `0x213B2A`.
- [x] Confirmar o destino no preflight do ELF real.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Runtime: `Unresolved JmpReg` em `0x213B2A`, destino `0x2140B7`; HLE=514; syscalls desconhecidas=0.
- Preflight: 33 instruções desconhecidas, até `0x214768`.
- Runtime após a seed: `alvos indiretos sem registro=0`; execução alcançou `sub_23d790` e parou numa instrução desconhecida `0xD0` em `0x23D795`, seguida por um falso `Unresolved call 0xFFFFFFFF8442E75E` em `0x23D796`.
- Ainda sem submit GNM, flip ou primeiro frame.
