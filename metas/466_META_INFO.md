# Meta 466 — Registrar o alvo vtable `0x2DF7C0`

## Objetivo

Resolver a chamada virtual em `guest_pc=0x2DEA77`, cujo slot `+0x8` da vtable `0x50ED30` aponta para `0x2DF7C0`, e avançar o runtime do Limbo.

## Medição

- A Meta 465 registrou `0x386F70`, compilou a build canônica com código 0 e confirmou o avanço além de `0x2E3C76`.
- O runtime agora registra `source=0x2DEA77`, `this=0x165E930`, `vtable=0x50ED30`, slot `+0x8`, alvo `0x2DF7C0`.
- `0x2DF7C0` começa com prólogo `55 48 89 E5 53 50 48 89`; o preflight decodifica até `0x38AF90`.
- O alvo ainda não está registrado no C++ gerado.

## Critérios

- Confirmar que `0x2DF7C0` é a fronteira correta do método virtual do slot `+0x8`.
- Adicionar a seed mínima e validar a geração/registro do alvo.
- CTest passa 6/6; regenerar e compilar a build canônica; executar o runtime e confirmar avanço além de `0x2DEA77`.
- Atualizar docs e publicar no GitHub antes da próxima meta.
