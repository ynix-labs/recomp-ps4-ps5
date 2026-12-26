# Status — Meta 283

## Estado: Concluída (100%)

## Checklist
- [x] Descartar a hipótese anterior do campo sentinela em `sub_2ed090`.
- [x] Identificar em `sub_2e7650` o `TEST` de índice negativo `0xFFFFFF80` antes do salto por sinal.
- [x] Corrigir `SF` para `TEST r32, r32` com largura de 32 bits e completar as flags `CF`, `OF` e `PF`.
- [x] Adicionar teste focado da emissão de `TEST EAX, EAX`.
- [x] CTest completo passou: 6/6.
- [x] Regenerar e compilar `games/build/standalone/Limbo/build/Limbo.exe`.
- [x] Executar Limbo com `data.pak`: passou de `0x2E76EB`; próximo bloqueio em `0x2486C1`, acompanhado por alvos indiretos sem registro `0x1B7CA0` e `0x2E7B20`.

## Resultado
A Meta 283 corrigiu a interpretação de sinal de `TEST r32, r32`. O primeiro frame ainda não apareceu; o rastreamento segue na Meta 284.
