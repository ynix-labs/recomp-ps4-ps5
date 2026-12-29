# Meta 452 — Registrar o destino indireto `0x3A8C0` do salto em `0x379C6`

## Objetivo

Adicionar `0x3A8C0` ao conjunto de endereços iniciais recompilados para resolver o `JmpReg` observado em `0x379C6`.

## Evidência

- A Meta 451 registrou `0x3A880`; CTest passou 6/6, a build canônica compilou e o runtime passou pelo salto em `0x37A52`.
- O novo bloqueio é `Unresolved JmpReg` em `0x379C6`, destino `0x3A8C0`.
- O preflight a partir de `0x3A8C0` alcança um caminho incompleto em `0x1A3898`; a seed precisa ser validada pela geração e pelo runtime.

## Critérios

- Adicionar `0x3A8C0` ao manifesto de seeds do Limbo e ao teste de encaminhamento do manifesto.
- Rodar CTest, regenerar e compilar a build canônica e executar Limbo.
- Registrar o próximo bloqueio, atualizar documentação e publicar a meta no GitHub.
