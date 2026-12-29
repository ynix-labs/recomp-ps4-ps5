# Status — Meta 465

## Estado: Concluída (100%)

- [x] Confirmar chamada vtable em `0x2E3C76`, slot `+0x8` de `0x50F110`, alvo `0x386F70`.
- [x] Confirmar prólogo e decodificação do método até `0x386FB0`.
- [x] Adicionar a seed `0x386F70` sem duplicar função.
- [x] CTest passou 6/6 e tools passou 14/14.
- [x] Regenerar e compilar a build canônica com código 0.
- [x] Executar o runtime e confirmar avanço além de `0x2E3C76`.
- [x] Atualizar docs e criar a Meta 466 antes de publicar.

## Resultado medido

- `0x386F70` foi registrado e a chamada em `0x2E3C76` passou.
- O runtime avançou até `guest_pc=0x2DEA77`: chamada vtable sem alvo registrado `0x2DF7C0`, vtable `0x50ED30`, slot `+0x8`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
