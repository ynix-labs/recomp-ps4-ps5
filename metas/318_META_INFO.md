# Meta 318 — Resolver wrappers vtable do Limbo

## Objetivo
Registrar e completar os wrappers `0x386c00` e `0x386cc0`, que interrompiam o Limbo em `0x2dea77` depois que chamadas indiretas sem destino passaram a falhar explicitamente.

## Evidência inicial
- A Meta 317 fez o runtime parar explicitamente em `Unresolved CallMemDisp at 0x2DEA77`, destino `0x386c00`.
- A execução anterior também observou `0x386cc0` em `source=0x2DEA77`.
- A inspeção do C++ gerado mostrou que ambos são wrappers decodificados: `0x386c00` termina em salto para `0x38af90`; `0x386cc0` executa o caminho virtual e também termina no thunk de import.
- `0x38af90` é o thunk PLT de `_ZdlPv`, emitido como chamada a `ps4::runtime::orbis::scec_free`. O preflight isolado não tem contexto de relocação e o classifica como incompleto, embora o gerador resolva a importação.
- As seeds `0x386c00` e `0x386cc0` foram adicionadas ao manifesto. Build e CTest passaram; a execução ultrapassou `0x2dea77` e agora para em `0x2fdb8`, alvo virtual `0x2fb60`.

## Escopo
Inspecionar bytes guest e contexto de chamada dos destinos, localizar a primeira instrução incompleta e corrigir o lifter/limites de função com um teste pequeno. Depois adicionar somente destinos completamente decodificáveis ao manifesto, regenerar/compilar uma build e executar.

## Critérios de conclusão
- Os dois wrappers estão no manifesto e são emitidos até o thunk de import resolvido.
- CTest passou 6/6 e as ferramentas Python passaram 11/11.
- A build única do Limbo terminou com código 0; execução medida avançou de `0x2dea77` para `0x2fdb8`.
- O novo bloqueio está registrado na Meta 319; não houve primeiro frame.
