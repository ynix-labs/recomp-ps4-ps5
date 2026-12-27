# Meta 346 — Registrar o alvo vtable `0x3ea90`

## Objetivo
Investigar e registrar o alvo vtable `0x3ea90` chamado em `0x6fd86`, avançando o runtime do Limbo.

## Evidência inicial
- A Meta 345 adicionou `0x6fd20`; o runtime passou pela chamada em `0x6a6c5`.
- A execução mais recente parou em `Unresolved CallMemDisp at 0x6FD86`, com `this=0x2CD0`, vtable `0x4F1030` e destino guest `0x3EA90`.
- HLE=509 e syscalls desconhecidas=0. Ainda não há janela ou primeiro frame.
- Depois de adicionar `0x3ea90`, a execução mediu outro caminho concorrente e parou em `Unresolved CallMemDisp at 0x6A72C`, com destino guest `0x2F4340`. Não há base para ordenar os dois despachos entre threads.

## Escopo
Adicionar `0x3ea90` ao manifesto cumulativo, regenerar e compilar a build canônica única do Limbo, executar e registrar o próximo estado.

## Critérios de conclusão
- `0x3ea90` está presente na saída recompilada e a execução passa pela chamada ou revela o próximo bloqueio.
- Build única concluída, CTest 6/6 e cobertura do ELF medidas.
- Atualizar documentação e publicar no GitHub sem alegar primeiro frame sem observação direta.
