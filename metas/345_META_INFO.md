# Meta 345 — Registrar o alvo vtable `0x6fd20`

## Objetivo
Investigar e registrar o alvo vtable `0x6fd20` chamado em `0x6a6c5`, avançando o runtime do Limbo.

## Evidência inicial
- A Meta 344 adicionou `0x1b93f0`; o runtime avançou além do salto em `0x193892`.
- A execução mais recente parou em `Unresolved CallMemDisp at 0x6A6C5`, com `this=0x4F40`, vtable `0x4F34C0` e destino guest `0x6FD20`.
- HLE=509 e syscalls desconhecidas=0. Ainda não há janela ou primeiro frame.
- Depois de semear `0x6fd20`, o runtime avançou para `Unresolved CallMemDisp at 0x6FD86`, com `this=0x2CD0`, vtable `0x4F1030` e destino guest `0x3EA90`.

## Escopo
Adicionar `0x6fd20` ao manifesto cumulativo, regenerar e compilar a build canônica única do Limbo, executar e registrar o próximo estado.

## Critérios de conclusão
- `0x6fd20` está presente na saída recompilada e a execução passa pela chamada ou revela o próximo bloqueio.
- Build única concluída, CTest 6/6 e cobertura do ELF medidas.
- Atualizar documentação e publicar no GitHub sem alegar primeiro frame sem observação direta.
