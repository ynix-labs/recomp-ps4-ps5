# Status — Meta 395

## Estado: Em andamento

- [x] Reproduzir o erro de 624 contra 8.720 bytes em execução de 30 segundos.
- [x] Medir CTest 6/6 e cobertura atual: 10.662 funções, 611.704 instruções, 2.432 desconhecidas.
- [ ] Mapear campos e leituras de `sub_219BE0` até a origem no registro 1352.
- [ ] Confirmar se o payload referencia dados externos ou se existe erro de interpretação/carga.
- [ ] Registrar o diagnóstico validado e a próxima correção mínima.

## Execução observada

- `sceVideoOutRegisterBuffers` registrou três buffers com resultado 0.
- O parser reportou `shaderBinarySize 624 is not equal to Program size 8720`.
- Em 30 segundos, submits GNM = 0 e flips = 0; ainda sem primeiro frame.

## Publicação

- Meta criada antes da implementação/alteração de código.
- Testes e build canônica permanecem verdes no estado inicial desta meta.
