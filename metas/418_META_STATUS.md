# Status — Meta 418

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x3D280` na chamada em `0x2942B`.
- [x] Confirmar `this=0x280E460` e vtable `0x4F0F10`.
- [x] Executar preflight de `0x3D280` no ELF real (34 instruções até `0x3D2DC`).
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo (código 0).
- [x] Passar CTest (6/6) e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 417 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x2A3DA` e parou em `Unresolved CallMemDisp` em `0x2942B`, destino `0x3D280`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.

## Validação final

- A seed `0x3D280` foi adicionada ao manifesto cumulativo e ao teste da ferramenta.
- Build canônica concluída com código 0; CTest passou 6/6.
- Runtime ultrapassou os dispatches vtable anteriores (`alvos indiretos sem registro=0`) e revelou leitura inválida em `0x29878`, endereço `0xFFFFFEF4`.
- O preflight de `0x29861` identifica bytes `4C 0B BD 60 FF FF FF C5`: a instrução `OR R15, qword ptr [RBP-0xA0]` começa em `0x29865`, mas não é decodificada, e os bytes seguintes são interpretados como `mov ebp, imm32`. A Meta 419 implementa essa instrução.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
