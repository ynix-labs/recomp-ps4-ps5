# Status — Meta 407

## Estado: Concluída (100%)

- [x] Capturar o destino `0x1B919E` em `0x1B919C`.
- [x] Executar preflight e localizar a jump table em `0x1B93A4`.
- [x] Confirmar que o destino `0x1B919E` cai no bloco guest antes da jump table em `0x1B93A4`.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e repetir a execução do runtime.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1B919E`: código decodificado até `0x1B93A4`; tabela subsequente reportada como instruções desconhecidas.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: o salto em `0x1B919C` avançou; o próximo bloqueio é `Unresolved CallMemDisp` em `0x395B5`, destino vtable `0x3ADF0`, com `this=0x2804670` e vtable `0x4F0B40`.
- Ainda sem submit GNM, flip ou primeiro frame.
