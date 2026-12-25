# Meta 266 — Inicialização de `_Winit` no Limbo

## Objetivo
Resolver o import `-Bl9-SZ2noc#o#n` (`std::_Winit` constructor) que encerra a inicialização do Limbo em `0x510BF8`.

## Escopo técnico
- Associar o NID do construtor `_Winit` ao runtime HLE.
- Preservar o ponteiro `this` e o fluxo de inicialização wide-stream do runtime.
- Adicionar teste direcionado do handler e do NID.
- Compilar, passar `ctest`, regenerar/recompilar o Limbo e executar para medir o próximo bloqueio.

## Critério de conclusão
O import é resolvido e a execução do Limbo avança além de `0x510BF8`; as seis suítes passam e o executável recompila.
