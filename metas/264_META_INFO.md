# Meta 264 — Import `sceKernelReadTsc` do Limbo

## Objetivo
Resolver o import `-2IRUCO--PM#n#l` (`sceKernelReadTsc`) que encerra a inicialização do Limbo em `0x511018`.

## Escopo técnico
- Associar o NID de `sceKernelReadTsc` ao handler HLE de `libkernel`.
- Retornar um contador monotônico de ciclos compatível com a plataforma host.
- Adicionar teste direcionado do handler e do NID.
- Compilar, passar `ctest`, recompilar e executar o Limbo para medir o próximo bloqueio.

## Critério de conclusão
O import é resolvido e a execução do Limbo avança além de `0x511018`; as seis suítes passam e o executável recompila.
