# Meta 167 — `sceNetCtlGetInfo` PS5

## Objetivo
Implementar `sceNetCtlGetInfo` (NID `obuxdTiwkF8`) para os campos básicos de conectividade/IP usados pelo binário PPSA21703, registrando os códigos consultados e os offsets guest cobertos.

## Escopo
1. Confirmar códigos de informação e layout guest por call sites PS5/headers públicos antes de escrever o buffer.
2. Retornar estado offline coerente e preencher somente campos cujo layout esteja confirmado.
3. Testar códigos suportados e inválidos; build, `ctest` e cobertura PS5.
