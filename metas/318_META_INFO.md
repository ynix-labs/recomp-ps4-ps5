# Meta 318 — Completar o alvo vtable `0x386c00`

## Objetivo
Investigar e completar o alvo indireto `0x386c00` (com `0x386cc0` como segundo destino observado) que agora interrompe o Limbo em `0x2dea77` após a semântica correta de chamadas indiretas pendentes.

## Evidência inicial
- A Meta 317 fez o runtime parar explicitamente em `Unresolved CallMemDisp at 0x2DEA77`, destino `0x386c00`.
- A execução anterior também observou `0x386cc0` em `source=0x2DEA77`.
- O preflight marca ambos incompletos: `0x386c00` termina em `0x38af90` após 12 instruções; `0x386cc0` termina em `0x386d14` após 30 instruções. Preflight desses pontos reporta instrução incompleta em `0x38af90`.
- Não incluir esses destinos no manifesto até completar ou explicar o caminho de decodificação.

## Escopo
Inspecionar bytes guest e contexto de chamada dos destinos, localizar a primeira instrução incompleta e corrigir o lifter/limites de função com um teste pequeno. Depois adicionar somente destinos completamente decodificáveis ao manifesto, regenerar/compilar uma build e executar.

## Critérios de conclusão
- A instrução/caminho que torna `0x386c00` incompleto está identificada e corrigida ou segmentada corretamente.
- Testes, CTest, build única e execução medidos; próximo bloqueio registrado.
- Cobertura e documentação atualizadas e publicadas; sem alegar primeiro frame antes de observá-lo.
