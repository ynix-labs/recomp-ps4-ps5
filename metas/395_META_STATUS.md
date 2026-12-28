# Status — Meta 395

## Estado: Concluída (100%)

- [x] Reproduzir o erro de 624 contra 8.720 bytes em execução de 30 segundos.
- [x] Medir CTest 6/6 e cobertura atual: 10.662 funções, 611.704 instruções, 2.432 desconhecidas.
- [x] Confirmar nos bytes reais que as três instruções MOVZX usam `[rcx+rsi+disp]`.
- [x] Corrigir o decoder para reaproveitar o parser de operandos SIB.
- [x] Emitir o índice SIB no endereço de leituras MOVZX.
- [x] Adicionar teste de `MOVZX` byte com SIB, destino estendido por REX.R e expressão emitida.
- [x] Passar CTest 6/6 e compilar a build canônica do Limbo (código 0).
- [x] Confirmar no C++ regenerado que `0x219C93`, `0x219C9B` e `0x219CA5` incluem `rsi`.
- [x] Executar por 30 segundos: o erro 624/8720 desapareceu e a execução avançou até um salto indireto sem destino registrado.
- [x] Atualizar docs e publicar no GitHub.

## Execução observada

- `sceVideoOutRegisterBuffers` registrou três buffers com resultado 0.
- O parser não repetiu `shaderBinarySize 624 is not equal to Program size 8720`.
- Em 30 segundos, o runtime encontrou `Unresolved JmpReg at 0x1B919C`, destino `0x1B920F`; submits GNM = 0 e flips = 0.

## Publicação

- Meta criada antes da implementação/alteração de código.
- Testes e build canônica permanecem verdes no estado inicial desta meta.
