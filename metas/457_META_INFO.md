# Meta 457 — Registrar o destino indireto `0x3E010` do salto em `0x25042`

## Objetivo

Adicionar `0x3E010` ao conjunto de endereços iniciais recompilados para resolver o `JmpReg` observado em `0x25042`.

## Evidência

- A Meta 456 compilou a build canônica (`limbo: 0`) e CTest passou 6/6.
- O runtime passou pelo destino `0x3A5C8` e parou com `Unresolved JmpReg` em `0x25042`, destino `0x3E010`.
- A medição registrou `HLE=517`, zero syscalls desconhecidas e um alvo indireto sem registro.

## Critérios

- Validar o destino `0x3E010` no ELF do Limbo e adicioná-lo ao manifesto cumulativo de seeds.
- Rodar testes, regenerar/compilar a build canônica e executar Limbo.
- Registrar o próximo bloqueio, atualizar documentação e publicar a meta no GitHub.
