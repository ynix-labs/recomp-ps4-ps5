# Meta 450 — Registrar o destino indireto `0x3AAE0` do salto em `0x37A24`

## Objetivo

Adicionar `0x3AAE0` ao conjunto de funções recompiladas para resolver o `JmpReg` observado em `0x37A24`.

## Evidência

- A Meta 449 registrou `0x3AB40`; a build canônica compilou e o runtime passou pelo salto em `0x37902`.
- O novo bloqueio é `Unresolved JmpReg` em `0x37A24`, destino `0x3AAE0`.
- O preflight de `0x3AAE0` decodifica 24 instruções até `0x3AB0C`.

## Critérios

- Adicionar `0x3AAE0` ao manifesto de seeds do Limbo e ao teste de encaminhamento do manifesto.
- Rodar CTest, regenerar e compilar a build canônica e executar Limbo.
- Registrar o próximo bloqueio, atualizar documentação e publicar a meta no GitHub.
