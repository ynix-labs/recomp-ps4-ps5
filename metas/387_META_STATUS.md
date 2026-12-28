# Status — Meta 387

## Estado: Concluída (100%)

- [x] Adicionar `0x2F7C0` ao manifesto de seeds.
- [x] Confirmar que o destino é gerado e registrado.
- [x] Passar CTest e compilar a build canônica.
- [x] Executar o Limbo e registrar o próximo bloqueio em `0x2F82D`.
- [x] Atualizar documentação e abrir a Meta 388 antes da publicação.

## Medição inicial

- `sub_2f390` executa após a correção do HLE de semáforo.
- A execução gerada registrou `0x2F7C0` e passou pela chamada indireta em `0x2F39B`.
- O próximo bloqueio surgiu em `0x2F82D` no worker `0x2F390`, agora coberto pela Meta 388.
- CTest: 6/6 aprovado; build canônica terminou com código `0`.
- Primeiro frame: não alcançado (`window=1`, `submits=0`, `packets=0`, `draws=0`, `flips=0`).
