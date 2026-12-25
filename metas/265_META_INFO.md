# Meta 265 — Inicialização de `std::ios_base` no Limbo

## Objetivo
Resolver o import `sqWytnhYdEg#o#n` (`std::ios_base::Init` constructor) que encerra a inicialização do Limbo em `0x510BE8`.

## Escopo técnico
- Associar o NID do construtor `std::ios_base::Init` ao runtime HLE.
- Implementar a inicialização mínima compatível com o estado de streams globais do runtime.
- Adicionar teste direcionado do handler e do NID.
- Compilar, passar `ctest`, regenerar/recompilar o Limbo e executar para medir o próximo bloqueio.

## Critério de conclusão
O import é resolvido e a execução do Limbo avança além de `0x510BE8`; as seis suítes passam e o executável recompila.
