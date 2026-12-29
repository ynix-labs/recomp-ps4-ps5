# Meta 467 — Registrar o destino do salto em `0x21E9D5`

## Objetivo

Resolver o salto indireto em `guest_pc=0x21E9D5`, que aponta para `0x21E9E8`, e avançar o runtime do Limbo.

## Medição

- A Meta 466 registrou `0x2DF7C0`, compilou a build canônica com código 0 e removeu a chamada vtable `0x2DEA77` como erro atual.
- O runtime agora para com `Unresolved JmpReg at 0x21E9D5`, alvo observado `0x21E9E8`.
- `0x21E9E8` começa com `B9 02 00 00 00 E9 9F 01`; o preflight decodifica 40 instruções até `0x21EAA6`.
- O destino ainda não está registrado no C++ gerado.

## Critérios

- Confirmar que `0x21E9E8` é um destino de código válido para o salto indireto.
- Registrar o destino sem criar duplicidade e validar a chamada indireta.
- CTest passa 6/6; regenerar/compilar a build canônica e confirmar avanço além de `0x21E9D5`.
- Atualizar docs e publicar no GitHub antes da próxima meta.
