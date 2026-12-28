# Status — Meta 393

## Estado: Em andamento

- [x] Confirmar o registro 1352, hash `0x479D7518`, tamanho `0x270` e identidade dos primeiros 32 bytes.
- [x] Reproduzir o diagnóstico do parser após reiniciar: 624 bytes contra 8.720 esperados.
- [x] Capturar o objeto parseado: offsets calculados `0xDC8`, `0x19D8` e `0x2178` ultrapassam a entrada de `0x270` bytes.
- [ ] Explicar quais campos produzem esses offsets e o fim calculado em `0x2210`.
- [ ] Definir se o payload requer transformação, está truncado ou se o parser recebe dados/argumentos incorretos.
- [ ] Corrigir a causa raiz e cobri-la em teste.
- [ ] Passar CTest e build canônica do Limbo.
- [ ] Executar o Limbo e medir submits GNM e flips.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- CTest: 6/6 passaram.
- Cobertura: 10.662 funções, ~99,6% decodificado.
- Execução: 10 segundos; sem primeiro frame, zero submits GNM e zero flips observados.
- Build canônica após instrumentação adicional: `python tools/ynix_query.py build limbo --jobs 3` retornou 0; CTest passou 6/6.
