# Status — Meta 406

## Estado: Concluída (100%)

- [x] Capturar o destino guest `0x1BB7BD` no salto em `0x1BB63E`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1BB7BD`.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1BB7BD`: 25 instruções decodificadas, até `0x1BB805`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime de validação voltou a encontrar outro destino de jump table em `0x1B919C`, `0x1B919E`, antes do alvo `0x1BB63E` visto na execução anterior. O endereço `0x1B919E` cai no bloco da jump table que termina em `0x1B93A4`.
- Ainda sem submit GNM, flip ou primeiro frame.
