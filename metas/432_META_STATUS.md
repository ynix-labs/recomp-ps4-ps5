# Status — Meta 432

## Estado: Concluída (100%)

- [x] Identificar `QhnyReteJ1M#f#f` como `sceGnmDrawInitDefaultHardwareState175`.
- [x] Registrar o import no perfil PS4.
- [x] Implementar e testar o handler HLE.
- [x] Passar CTest, regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar docs e publicar o estado medido no GitHub.

## Medição inicial

- A build da Meta 431 executou `sceGnmSetPsShader` e chegou a `Unresolved import QhnyReteJ1M#f#f at 0x511930`.
- Não há submit GNM, flip ou primeiro frame confirmado.

## Validação final

- O import `QhnyReteJ1M#f#f` está mapeado para `sceGnmDrawInitDefaultHardwareState175` no perfil PS4.
- O handler no-op registrou uma chamada e retornou 0; o relatório de runtime contabilizou `sceGnmDrawInitDefaultHardwareState175 x1`.
- Build canônica compilada; CTest passou 6/6.
- O runtime passou pelo import e chegou a `Unresolved CallMemDisp at 0x1A6A30`, destino vtable `0x2EA970`.
- Preflight do alvo decodifica 1 instrução em `0x2EA970`. Ainda sem submit GNM, flip ou primeiro frame.
