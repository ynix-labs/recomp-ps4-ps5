# Status — Meta 393

## Estado: Em andamento

- [x] Confirmar o registro 1352, hash `0x479D7518`, tamanho `0x270` e identidade dos primeiros 32 bytes.
- [x] Reproduzir o diagnóstico do parser após reiniciar: 624 bytes contra 8.720 esperados.
- [ ] Explicar os campos que produzem o tamanho esperado de 8.720 bytes.
- [ ] Definir se o payload requer transformação, está truncado ou se o parser recebe dados/argumentos incorretos.
- [ ] Corrigir a causa raiz e cobri-la em teste.
- [ ] Passar CTest e build canônica do Limbo.
- [ ] Executar o Limbo e medir submits GNM e flips.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- CTest: 6/6 passaram.
- Cobertura: 10.662 funções, ~99,6% decodificado.
- Execução: 10 segundos; sem primeiro frame, zero submits GNM e zero flips observados.
