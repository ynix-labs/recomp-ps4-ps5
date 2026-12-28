# Status — Meta 396

## Estado: Concluída (100%)

- [x] Capturar `Unresolved JmpReg` em `0x1B919C` com destino `0x1B920F` após a correção do parser.
- [x] Confirmar que `0x1B920F` é código guest válido no ELF.
- [x] Adicionar o destino ao manifesto cumulativo de seeds e ao teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo (código 0).
- [x] Passar CTest 6/6 e executar Limbo por 30 segundos.
- [x] Confirmar avanço além de `0x1B919C` até a chamada virtual em `0x1B92D0`.
- [x] Atualizar docs, manter uma única saída canônica e publicar no GitHub.

## Medição inicial

- CTest: 6/6 passaram.
- Cobertura: 10.662 funções, 611.704 instruções, 2.432 desconhecidas.
- Runtime 30 s: destino `0x1B920F` resolvido; o próximo gargalo é `Unresolved CallMemDisp` em `0x1B92D0`, destino vtable `0x1B9580`; submits e flips seguem em zero.
- Limpeza: 188 `.cpp` gerados e 2 objetos fora do CMake ativo removidos; a build do Limbo permanece em `games/build/standalone/Limbo/build`.
