# Meta 448 — Implementar `VROUNDSS` em `0x223B1B`

## Objetivo

Decodificar e emitir `VROUNDSS` para impedir o desalinhamento que altera `RBP` no caminho de inicialização do Limbo.

## Evidência

- A execução da Meta 447 passou pelo bloqueio em `0x21BB23` e avançou até `0x223C2A`.
- O preflight em `0x223B1B` identifica cinco instruções desconhecidas e bytes `C4 E3 79 0A C9 01 C5 FA`.
- `C4 E3 79 0A C9 01` é `VROUNDSS xmm1, xmm0, xmm1, 1`; o opcode VEX de 6 bytes está sendo tratado como bytes independentes, o que corrompe o fluxo de instruções e os registradores antes de `0x223C2A`.

## Critérios

- Decodificar `VROUNDSS` com fonte registrador ou memória, preservando o comprimento e os operandos VEX.
- Emitir a semântica dos quatro modos de arredondamento do imediato e preservar os lanes superiores do primeiro operando.
- Adicionar testes de decode e emissão para as formas registrador e memória.
- Rodar CTest, gerar e compilar a build canônica, executar Limbo e registrar o próximo bloqueio.
