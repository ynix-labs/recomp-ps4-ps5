# Status — Meta 455

## Estado: Concluída (100%)

- [x] Capturar os slots da vtable `0x4F0B40` em runtime.
- [x] Validar os destinos novos por preflight e separar os dois com instruções desconhecidas.
- [x] Adicionar os 51 destinos validados ao manifesto e ao teste.
- [x] Rodar CTest, regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 454: CTest 6/6; build canônica código 0; dump de 62 slots em `0x4F0B40`.
- `0x3A950` não decodifica na entrada; `0x3B2B0` apresenta opcode desconhecido em `0x3B4B5` após 84 instruções.
- O runtime passou por `0x37992 → 0x3A530` e parou em `Unresolved JmpReg` em `0x3A57F`, destino `0x3A5C8`; preflight decodifica 15 instruções até `0x3A790` (Meta 456).
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
