# Meta 391 — Rastrear a falha de tamanho do shader do Limbo

## Objetivo

Identificar e corrigir a origem do erro `shaderBinarySize 624 is not equal to Program size 8720` emitido pelo ELF do Limbo durante o startup gráfico.

## Evidência

- A Meta 390 registrou `sceVideoOutRegisterBuffers` em `guest_pc=0x1B8244` com `handle=1`, `count=3` e retorno `0`.
- Durante 30 segundos não houve chamada a `sceGnmSubmitCommandBuffers` nem `sceVideoOutSubmitFlip` nos logs.
- O texto `shaderBinarySize` está presente no ELF original do Limbo (offset de arquivo `0x3D9DB7`) e não no `data.pak`; o aviso vem do próprio código guest.
- O runtime permaneceu ativo até o timeout `124`; primeiro frame não confirmado.

## Critérios

- Mapear o texto e o callsite guest do aviso para a função que compara o tamanho do shader.
- Determinar a origem dos valores `624` e `8720` no asset/API usado pelo Limbo.
- Corrigir a incompatibilidade no caminho de shader e validar com testes e build canônica.
- Executar o Limbo e medir se a submissão GNM e o primeiro flip avançam.
