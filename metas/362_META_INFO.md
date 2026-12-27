# Meta 362 — Implementar HLE de `getpagesize`

## Objetivo

Resolver o import de libkernel `k+AXqu2-eBc#A#B` identificado como `getpagesize` em `guest_pc=0x628820` e retornar o tamanho de página guest de 4096 bytes.

## Evidência

- Após a Meta 361, o runtime não para mais no import `aPcyptbOiZs#A#B` (`sigprocmask`) em `0x6287F0`.
- A execução alcança o slot `0x628820` e registra `Unresolved import k+AXqu2-eBc#A#B`.
- O catálogo público de NIDs associa `k+AXqu2-eBc` a `getpagesize` de libkernel.

## Escopo

Registrar o NID no `NidResolver`, implementar o HLE de `getpagesize` e testar o retorno de 4096 (`0x1000`).

## Critérios de conclusão

- O NID `k+AXqu2-eBc` resolve para um HLE que retorna `0x1000` em `RAX`.
- CTest e build canônica passam; a execução CLI avança além de `0x628820` ou revela o próximo bloqueio.
- Registrar o resultado e atualizar documentação/meta antes do push ao GitHub.
- Não declarar primeiro frame sem evidência direta.
