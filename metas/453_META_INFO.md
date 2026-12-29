# Meta 453 — Registrar o destino indireto `0x3A900` do salto em `0x379F6`

## Objetivo

Adicionar `0x3A900` ao conjunto de endereços iniciais recompilados para resolver o `JmpReg` observado em `0x379F6`.

## Evidência

- A Meta 452 registrou `0x3A8C0`; CTest passou 6/6, a build canônica compilou e o runtime passou pelo endereço.
- O novo bloqueio é `Unresolved JmpReg` em `0x379F6`, destino `0x3A900`.
- O preflight do destino segue até um caminho incompleto em `0x1A3898`, compartilhado com o método anterior; a execução da seed deve validar esse fluxo.

## Critérios

- Adicionar `0x3A900` ao manifesto de seeds do Limbo e ao teste de encaminhamento do manifesto.
- Rodar CTest, regenerar e compilar a build canônica e executar Limbo.
- Registrar o próximo bloqueio, atualizar documentação e publicar a meta no GitHub.
