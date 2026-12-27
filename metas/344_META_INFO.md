# Meta 344 — Registrar o destino guest `0x1b93f0`

## Objetivo
Investigar e registrar o destino guest `0x1b93f0` do salto indireto em `0x193892`, avançando o bootstrap do Limbo.

## Evidência inicial
- A Meta 343 adicionou `0x1b9810`; a execução passou por essa função.
- O runtime parou em `Unresolved JmpMemDisp at 0x193892`, com `this=0x1649B30`, vtable `0x502D10` e destino guest `0x1B93F0`.
- O diagnóstico de tamanho de shader 624/544 está no SELF do Limbo; a execução segue após imprimi-lo.
- Após adicionar `0x1b93f0`, o runtime avançou e a execução seguinte parou em outro caminho: chamada vtable em `0x6A6C5`, destino `0x6FD20`.

## Escopo
Adicionar `0x1b93f0` ao manifesto cumulativo, regenerar e compilar a build canônica única do Limbo, executar e registrar o próximo estado.

## Critérios de conclusão
- `0x1b93f0` está presente na saída recompilada e a execução passa pelo salto ou revela o próximo bloqueio.
- Build única concluída, CTest 6/6 e cobertura do ELF medidas.
- Atualizar documentação e publicar no GitHub sem alegar primeiro frame sem observação direta.
