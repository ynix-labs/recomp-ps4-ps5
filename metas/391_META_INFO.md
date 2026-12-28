# Meta 391 — Localizar a comparação de tamanho do shader do Limbo

## Objetivo

Localizar no código guest a comparação que emite `shaderBinarySize 624 is not equal to Program size 8720` e mapear seus argumentos e chamador. A origem do payload foi identificada na Meta 392; sua divergência segue na Meta 393.

## Evidência

- A Meta 390 registrou `sceVideoOutRegisterBuffers` em `guest_pc=0x1B8244` com `handle=1`, `count=3` e retorno `0`.
- Durante 30 segundos não houve chamada a `sceGnmSubmitCommandBuffers` nem `sceVideoOutSubmitFlip` nos logs.
- O aviso passa por `scec_printf` no callsite guest `0x219D90`, dentro de `sub_219BE0`; o formato guest está em `0x3D6F1F`.
- O texto de comparação `shaderBinarySize %u is not equal to Program size %ld` está no ELF original no offset `0x3D9E36` (VA `0x3D5D16`), não no `data.pak`.
- O runtime reporta os valores `624` e `8720`; o código guest entra no ramo de erro ao comparar os tamanhos.
- Análise do chamador `0x1B8F89`: ele passa ao parser o ponteiro em `[rbp-208]` e o tamanho em `[rbp-200]`; a preparação dos campos ocorre em `sub_18CD70`, chamada em `0x1B8F52`.
- O runtime permaneceu ativo até o timeout `124`; primeiro frame não confirmado.

## Critérios

- Mapear o texto e o callsite guest do aviso para a função que compara o tamanho do shader.
- Mapear a comparação, o callsite guest e os campos entregues pelo chamador.
- Transferir a identificação do registro e a correção do payload para as metas seguintes.
