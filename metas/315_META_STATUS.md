# Status — Meta 315

## Estado: Concluída (100%)

## Checklist
- [x] Capturar o destino indireto e a instrução que consumia seu retorno em `0x7306b`/`0x7dbe8`.
- [x] Confirmar que o salto sem registro retornava silenciosamente e deixava o endereço inválido em RAX.
- [x] Fazer `JMP` indireto não resolvido registrar e lançar exceção, impedindo a escrita posterior com endereço inválido.
- [x] Adicionar testes de emissão para `JMP RAX`, thunk RIP-relative e vtable `[reg+disp]`.
- [x] Rodar CTest, build única do Limbo e execução; atualizar documentação/GitHub.

## Evidência da execução
- A emissão de `JmpReg`, `JmpRipRelMem` e `JmpMemDisp` agora lança `std::runtime_error` depois de registrar alvo não resolvido; a execução não pode continuar como se o salto tivesse retornado.
- Testes: `cmake --build build -j 2` concluiu; CTest passou 6/6 em 45,64 s.
- A geração e a build canônica do Limbo passaram com código 0. Na execução de 15 s, a falha anterior em `0x7dbe8` não aconteceu; o runtime parou imediatamente em `Unresolved JmpMemDisp at 0x2DF3C3`, com alvo `0x386930` e 2 avisos de vtable.
- Nenhum primeiro frame. Esse bloqueio torna explícito o destino ausente; `0x386930` preflight-decodifica 2 instruções e `0x2e4070` decodifica 242, abrindo a Meta 316.
