# Status — Meta 461

## Estado: Concluída (100%)

- [x] Medir o novo erro de runtime em `guest_pc=0x245FDC`.
- [x] Capturar os bytes desconhecidos a partir de `0x245FD0`.
- [x] Identificar `C4 E3 79 0B C0 01` como `VROUNDSD` com imediato `1`.
- [x] Implementar decode/emissão de `VROUNDSD` register e memory forms.
- [x] Adicionar testes unitários para operandos, imediato, arredondamento por MXCSR e lanes superiores.
- [x] CTest passou 6/6; ferramentas passaram 14/14.
- [x] Relinkar `ps4recomp`, regenerar e compilar a build canônica com código 0.
- [x] Confirmar que o preflight ultrapassa `0x245FD0` e o runtime avança além de `0x245FDC`.
- [x] Atualizar documentação e publicar junto da próxima versão validada.

## Medição inicial

- Meta 460: CTest passou 6/6; build canônica terminou com código 0.
- Runtime atravessou `0x5B3016`; agora para em `0x245FDC` com escrita em `0x3FE0000000000000`.
- Próximo bloqueio observado: `VROUNDSD` ausente a partir de `0x245FD0`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.

## Resultado

- O decoder e emitter implementam `VROUNDSD` register/memory, imediato e uso do campo de arredondamento do MXCSR.
- CTest passou 6/6 e `python -m unittest discover -s tools/tests -v` passou 14/14.
- Após relink do `ps4recomp`, o preflight avançou além de `0x245FD0` e reportou o próximo grupo desconhecido em `0x245FE3`.
- A build canônica terminou com código 0. O runtime avançou de `0x245FDC` para `0x21EA43`, onde a Meta 462 investiga opcode `0x82`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
