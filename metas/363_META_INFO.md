# Meta 363 — Implementar HLE de `mmap` anônimo

## Objetivo

Resolver o import de libkernel `BPE9s9vQQXo#A#B` identificado como `mmap` em `guest_pc=0x6287D0`, cobrindo a alocação anônima privada usada no bootstrap do Limbo.

## Evidência

- Após a Meta 362, o runtime não para mais em `k+AXqu2-eBc#A#B` (`getpagesize`) no slot `0x628820`.
- A execução alcança `0x6287D0` e registra `Unresolved import BPE9s9vQQXo#A#B`.
- Os argumentos observados são `addr=0`, `length=4096`, `prot=3`, `flags=4098` (`MAP_PRIVATE | MAP_ANON`), `fd=-1`, `offset=0`.
- O catálogo público de NIDs associa `BPE9s9vQQXo` a `mmap` de libkernel.

## Escopo

Registrar o NID no `NidResolver` e implementar `mmap` para `MAP_PRIVATE | MAP_ANON` via alocador dinâmico/sparse de `MemorySpace`, respeitando tamanho, alinhamento e proteção. Retornar `MAP_FAILED` em falha e cobrir o caso real do Limbo com teste.

## Critérios de conclusão

- Um mapeamento anônimo privado de 4096 bytes retorna endereço alinhado e aceita leitura/escrita guest.
- CTest, build canônica e runtime CLI são registrados; a execução avança além do `mmap` ou revela o próximo bloqueio.
- Documentação/meta atualizada antes do push ao GitHub.
- Não declarar primeiro frame sem evidência direta.
