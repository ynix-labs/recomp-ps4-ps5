# Meta 371 — Resolver o import `zE-wXIZjLoM` do Limbo

## Objetivo

Identificar e resolver o import PS4 `zE-wXIZjLoM#A#B`, observado no slot guest `0x628650` durante a inicialização do Limbo.

## Evidência

- A Meta 370 registrou o destino guest `0x5BEAD0`; CTest passou 6/6 e a build canônica terminou com código 0.
- O runtime passou pelo `CallReg` em `0x5C7902`.
- A execução agora para em `Unresolved import zE-wXIZjLoM#A#B` no slot `0x628650`.
- Argumentos observados: `RDI=2684485640`, `RSI=0`, `RDX=40117272`.

## Escopo

Identificar o nome e a semântica do NID no contexto PS4, registrar o import no resolvedor e implementar o HLE mínimo compatível com os argumentos observados. Cobrir o mapeamento e o comportamento com testes e validar o startup do Limbo.

## Critérios de conclusão

- O NID resolve para o nome e handler corretos no perfil PS4.
- O handler possui testes de comportamento e casos inválidos relevantes.
- CTest passa 6/6, a build canônica termina com código 0 e o runtime ultrapassa o import ou revela o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
