# Status — Meta 359

## Estado: Concluída (100%)

## Checklist

- [x] Capturar os bytes do segmento ELF gerado para `0x5C8444`.
- [x] Identificar `8C 8F E8 00 00 00` como `MOV word ptr [RDI+0xE8], CS`.
- [x] Implementar decodificação e emissão do armazenamento de seletor de segmento.
- [x] Adicionar teste unitário direcionado.
- [x] Rodar CTest (6/6), build canônica (`limbo: 0`) e runtime de Limbo.
- [x] Confirmar que o runtime atravessou `0x5C8444` e avançou até o import `sigfillset` em `0x6287E8`.
- [x] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Build canônica: código 0; CTest: 6/6.
- Runtime passa por `FXSAVE` e `PUSHFQ`; falha após o decode desconhecido de `0x8C` em `0x5C8444`, seguido de chamada falsa em `0x5C8446`.
- Ainda sem primeiro frame.

## Validação final

- CTest: 6/6 aprovados; build canônica do Limbo: código 0.
- O C++ gerado em `0x5C8444` grava `ctx.segment_selectors[1]` em `[RDI+0xE8]` e segue alinhado até `0x5C844A`.
- Runtime passou pela instrução e parou no import `VkTAsrZDcJ0#A#B` (`sigfillset`) em `0x6287E8`, Meta 360. Ainda sem primeiro frame.
