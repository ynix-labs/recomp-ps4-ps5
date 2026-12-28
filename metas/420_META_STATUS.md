# Status — Meta 420

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x3D1A0` na chamada em `0x29987`.
- [x] Confirmar `this=0x280E4A0` e vtable `0x4F0F10`.
- [x] Executar preflight de `0x3D1A0` no ELF real (49 instruções até `0x3D221`).
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo (código 0).
- [x] Passar CTest (6/6) e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 419 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou a falha em `0x29878` e parou em `Unresolved CallMemDisp` em `0x29987`, destino `0x3D1A0`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.

## Validação final

- A seed `0x3D1A0` foi adicionada ao manifesto cumulativo e ao teste da ferramenta.
- Build canônica concluída com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x29987` e parou em outra chamada vtable, `0x29D95`, destino `0x3D0D0`, `this=0x280E460`, vtable `0x4F0F10`.
- Preflight de `0x3D0D0`: 20 instruções até `0x3D0FA`. VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
