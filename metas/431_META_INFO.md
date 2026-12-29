# Meta 431 — Resolver `sceGnmSetPsShader` no startup do Limbo

## Objetivo

Adicionar ao HLE PS4 o import real `bQVd5YzCal0#f#f` (`libSceGnmDriver::sceGnmSetPsShader`) que agora interrompe o startup do Limbo.

## Evidências

- A Meta 430 registrou `0x1BBEA0`; o runtime passou pela chamada vtable em `0x1A56C0`.
- A falha atual é `Unresolved import bQVd5YzCal0#f#f at 0x511938`.
- `tools/list_imports.py work/limbo/eboot.bin --contains bQVd5YzCal0` confirma que o import está ausente do `NidResolver`.
- O log de runtime mostra `RDI=0x2E7D10`, `RSI=40` e `RDX=0` no import.

## Critérios

- Resolver o NID exato no perfil PS4 para um HLE `sceGnmSetPsShader`.
- Implementar semântica mínima segura para os argumentos observados e registrar chamada/resultado no runtime.
- Adicionar teste de resolver e teste unitário do HLE.
- Passar CTest, gerar/compilar a build canônica e executar Limbo para medir o próximo evento.
- Atualizar documentação e publicar o resultado no GitHub.
