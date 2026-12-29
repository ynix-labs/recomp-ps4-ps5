# Status — Meta 445

## Estado: Concluída (100%)

- [x] Expandir o dump de slots da vtable até 65 entradas.
- [x] Cobrir no teste um slot além da 16ª entrada.
- [x] Rodar os testes direcionados (11/11) e CTest (6/6).
- [x] Adicionar 29 destinos com preflight utilizável ao manifesto e regenerar a build canônica.
- [x] Executar Limbo e registrar o próximo bloqueio.

## Medição inicial

- A Meta 444 avançou até `0x1A45AB → 0x1BCED0`, vtable `0x503090`, slot `+0x80`.
- HLE=517, syscalls desconhecidas=0, sem submit GNM, flip ou primeiro frame.
- Os primeiros 16 slots foram observados; os posteriores precisam ser expostos antes de montar o próximo lote.

## Resultado

- O logger listou 54 slots não nulos até `+0x200`, em uma linha. O runtime avançou até `0x1A45DB → 0x1BCFC0` (`+0x90`).
- 29 destinos adicionais passaram pela validação inicial e foram acrescentados ao manifesto; dois valores foram excluídos porque o preflight não conseguiu decodificar uma instrução na entrada (`0x1BEAC0`, `0x363220`).
- A build canônica terminou com código 0, CTest passou 6/6 e `python tools/tests/test_query.py` passou 11/11.
- O runtime confirmou `alvos indiretos sem registro=0`, HLE=517 e syscalls desconhecidas=0. Parou em leitura fora da memória em `guest_pc=0x21BAF1`; não houve submit GNM, flip ou primeiro frame. A Meta 446 investiga o acesso.
