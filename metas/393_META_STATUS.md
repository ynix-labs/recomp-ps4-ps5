# Status — Meta 393

## Estado: Substituída pela Meta 395

- [x] Confirmar o registro 1352, hash `0x479D7518`, tamanho `0x270` e identidade dos primeiros 32 bytes.
- [x] Reproduzir o diagnóstico do parser após reiniciar: 624 bytes contra 8.720 esperados.
- [x] Capturar o objeto parseado: offsets calculados `0xDC8`, `0x19D8` e `0x2178` ultrapassam a entrada de `0x270` bytes.
- [x] Encontrar a causa raiz da divergência: o decoder MOVZX omitia o índice SIB `rsi` em três leituras do parser.
- [x] Corrigir a semântica MOVZX/SIB e cobrir o caso em teste na Meta 395.
- [x] Passar CTest 6/6 e build canônica do Limbo (código 0).
- [x] Executar o Limbo por 30 segundos: o erro 624/8720 desapareceu e a execução avançou a um salto indireto ainda sem destino registrado.
- [x] Encerrar esta hipótese de payload como substituída pela correção do decoder na Meta 395.

## Medição inicial

- CTest: 6/6 passaram.
- Cobertura: 10.662 funções, ~99,6% decodificado.
- Execução: 10 segundos; sem primeiro frame, zero submits GNM e zero flips observados.
- Build canônica após instrumentação adicional: `python tools/ynix_query.py build limbo --jobs 3` retornou 0; CTest passou 6/6.
- Após a correção do layout runtime (Meta 394), execução por 30 segundos repetiu `624` vs. `8720`; a origem continua sendo o registro de boot, com zero submits GNM e zero flips.
