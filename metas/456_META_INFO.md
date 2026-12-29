# Meta 456 — Registrar o destino indireto `0x3A5C8` do salto em `0x3A57F`

## Objetivo

Adicionar `0x3A5C8` ao conjunto de endereços iniciais recompilados para resolver o `JmpReg` observado em `0x3A57F`.

## Evidência

- A Meta 455 adicionou 51 destinos da vtable `0x4F0B40` em lote; CTest passou 6/6 e a build canônica compilou.
- O runtime passou pelo destino `0x3A530` e parou em `Unresolved JmpReg` em `0x3A57F`, destino `0x3A5C8`.
- O preflight de `0x3A5C8` decodifica 15 instruções até `0x3A790`.

## Critérios

- Adicionar `0x3A5C8` ao manifesto de seeds do Limbo e ao teste de encaminhamento.
- Rodar CTest, regenerar e compilar a build canônica e executar Limbo.
- Registrar o próximo bloqueio, atualizar documentação e publicar a meta no GitHub.
