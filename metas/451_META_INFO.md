# Meta 451 — Registrar o destino indireto `0x3A880` do salto em `0x37A52`

## Objetivo

Adicionar `0x3A880` ao conjunto de funções recompiladas para resolver o `JmpReg` observado em `0x37A52`.

## Evidência

- A Meta 450 registrou `0x3AAE0`; a build canônica compilou e o runtime passou pelo salto em `0x37A24`.
- O novo bloqueio é `Unresolved JmpReg` em `0x37A52`, destino `0x3A880`.
- O preflight de `0x3A880` decodifica 16 instruções até `0x3A8A4`.

## Critérios

- Adicionar `0x3A880` ao manifesto de seeds do Limbo e ao teste de encaminhamento do manifesto.
- Rodar CTest, regenerar e compilar a build canônica e executar Limbo.
- Registrar o próximo bloqueio, atualizar documentação e publicar a meta no GitHub.
