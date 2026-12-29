# Status — Meta 443

## Estado: Concluída (100%)

- [x] Registrar `0x1BCCD0` no manifesto de seeds.
- [x] Atualizar o teste de encaminhamento do manifesto.
- [x] Passar os testes direcionados (11/11) e CTest (6/6).
- [x] Regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar docs e publicar o resultado no GitHub.

## Medição inicial

- A execução da Meta 442 passou por `0x1A4563 → 0x1BDD10` e parou em `0x1A4576 → 0x1BCCD0`.
- Nenhum submit GNM, flip ou primeiro frame foi confirmado.

## Resultado

- A build canônica `games/build/standalone/Limbo/build/Limbo.exe` terminou com código 0.
- CTest passou 6/6 e `python tools/tests/test_query.py` passou 11/11.
- O runtime passou por `0x1A4576 → 0x1BCCD0` e parou na próxima chamada vtable: `0x1A458D → 0x1BD7C0`, com `this=0x16A42D0`, vtable `0x503090`, HLE=517 e zero syscalls desconhecidas.
- Não houve submit GNM, flip ou primeiro frame. A Meta 444 vai expor os slots da vtable em memória para agrupar os próximos destinos observáveis.
