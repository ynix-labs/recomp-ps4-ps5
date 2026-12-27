# Meta 343 — Registrar o alvo guest `0x1b9810`

## Objetivo
Investigar e registrar o destino `0x1b9810` chamado em `0x19387E`, avançando o bootstrap do Limbo até a próxima falha observável.

## Evidência inicial
- A Meta 342 adicionou `0x197b80`; o runtime passou pelo despacho em `0x2d160`.
- A execução atual parou em `Unresolved CallMemDisp at 0x19387E`, destino guest `0x1b9810`, com HLE=509 e zero syscalls desconhecidas.
- Antes da parada, o processo imprimiu `shaderBinarySize 624 is not equal to Program size 544`; a mensagem ainda não foi ligada causalmente ao encerramento.
- Após registrar o destino, o runtime passou por `0x1b9810` e avançou até `Unresolved JmpMemDisp at 0x193892`, destino guest `0x1b93f0`.
- A frase completa do diagnóstico de tamanho está embutida no SELF do Limbo. O processo continua a execução depois dela, portanto ela não é a parada atual.

## Escopo
Adicionar `0x1b9810` ao manifesto cumulativo de seeds, regenerar e compilar a build canônica única do Limbo, executar e registrar o resultado. Manter a divergência de tamanho do shader como diagnóstico emitido pelo próprio jogo; a execução avançou além dela.

## Critérios de conclusão
- `0x1b9810` está presente na saída recompilada e a execução passa pela chamada.
- Build única concluída, CTest 6/6 e cobertura do ELF medidas.
- Atualizar documentação e publicar no GitHub sem alegar primeiro frame sem observação direta.
