# Meta 449 — Registrar o destino indireto `0x3AB40` do salto em `0x37902`

## Objetivo

Adicionar `0x3AB40` ao conjunto de funções recompiladas para resolver o `JmpReg` observado em `0x37902`.

## Evidência

- A Meta 448 implementou `VROUNDSS`; CTest passou 6/6 e a build canônica do Limbo terminou com código 0.
- O runtime passou pelo endereço que causava a corrupção de `RBP` e parou em `Unresolved JmpReg` em `0x37902`, destino `0x3AB40`.
- O preflight de `0x3AB40` decodifica 16 instruções até `0x3AB64`.

## Critérios

- Adicionar `0x3AB40` ao manifesto de seeds do Limbo e ao teste de encaminhamento do manifesto.
- Rodar CTest, regenerar e compilar a build canônica e executar Limbo.
- Registrar o próximo bloqueio, atualizar documentação e publicar a meta no GitHub.
