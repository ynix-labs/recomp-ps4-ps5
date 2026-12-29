# Status — Meta 466

## Estado: Em andamento

- [x] Medir o primeiro erro após registrar `0x386F70`.
- [x] Confirmar chamada vtable em `0x2DEA77`, slot `+0x8` de `0x50ED30`, alvo `0x2DF7C0`.
- [x] Confirmar prólogo e preflight decodificável até `0x38AF90`.
- [ ] Confirmar fronteira e comportamento do método em `0x2DF7C0`.
- [ ] Registrar o alvo e adicionar teste direcionado se necessário.
- [ ] CTest 6/6, build canônica e runtime até o próximo erro.
- [ ] Atualizar documentação e publicar no GitHub.

## Estado inicial

- CTest 6/6 e tools 14/14 passaram; a build canônica da Meta 465 terminou com código 0.
- Runtime: `HLE=500`, syscalls desconhecidas `0`, alvos indiretos sem registro `1`; primeiro frame ainda não confirmado.
