# Status — Meta 467

## Estado: Em andamento

- [x] Medir o erro atual após registrar `0x2DF7C0`.
- [x] Confirmar salto indireto `0x21E9D5 → 0x21E9E8`.
- [x] Confirmar bytes de entrada e 40 instruções decodificáveis no preflight.
- [ ] Confirmar a fronteira do destino `0x21E9E8`.
- [ ] Registrar o destino e testar a geração.
- [ ] CTest 6/6, build canônica e runtime até o próximo erro.
- [ ] Atualizar documentação e publicar no GitHub.

## Estado inicial

- CTest 6/6 e tools 14/14 passaram; a build canônica da Meta 466 terminou com código 0.
- Runtime: `HLE=517`, syscalls desconhecidas `0`, alvos indiretos sem registro `1`; primeiro frame ainda não confirmado.
