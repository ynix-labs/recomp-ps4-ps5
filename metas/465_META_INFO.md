# Meta 465 — Registrar o alvo vtable `0x386F70`

## Objetivo

Resolver a chamada virtual em `guest_pc=0x2E3C76`, cujo slot `+0x8` da vtable `0x50F110` aponta para `0x386F70`, e avançar o runtime do Limbo.

## Medição

- A Meta 464 passou CTest 6/6 e tools 14/14, gerou a seed `0x2E3670`, compilou a build canônica com código 0 e confirmou que a chamada anterior passou.
- O runtime agora registra `source=0x2E3C76`, `this=0x165EA00`, `vtable=0x50F110`, slot `+0x8`, alvo `0x386F70`.
- Não há função `sub_386f70` nem registro desse endereço no C++ gerado.
- O alvo começa com prólogo `55 48 89 E5 53 50 48 89`; o preflight decodifica até `0x386FB0`.

## Critérios

- Confirmar que `0x386F70` é a fronteira correta do método virtual do slot `+0x8`.
- Adicionar a seed mínima e testar a geração/registro do alvo, evitando função duplicada.
- CTest passa 6/6; regenerar e compilar a build canônica; executar o runtime e confirmar avanço além de `0x2E3C76`.
- Atualizar docs e publicar no GitHub antes da próxima meta.
