# Meta 366 — Identificar e resolver o import Limbo `f7KBOafysXo#A#B`

## Objetivo

Resolver o import `f7KBOafysXo#A#B` no slot guest `0x628790` como `libkernel:sceKernelGetModuleInfoFromAddr` e implementar o contrato de consulta do módulo principal usado pelo bootstrap do Limbo.

## Evidência

- A build canônica do Limbo concluiu com código 0 após a Meta 365.
- O runtime passou pelo salto guest `0x5C8E2B` para `0x5C8E68`.
- A execução seguinte falhou em `Unresolved import f7KBOafysXo#A#B at 0x628790`.
- O resumo registrou `HLE=0`, zero syscalls desconhecidas e zero alvos indiretos sem registro.
- A tabela de NIDs de [shadPS4](https://github.com/shadps4-emu/shadPS4/blob/main/src/core/libraries/kernel/process.cpp) identifica esse NID como `sceKernelGetModuleInfoFromAddr`; a estrutura e o comportamento estão descritos em [module.h](https://github.com/shadps4-emu/shadPS4/blob/main/src/core/module.h) e na declaração OpenOrbis de [libkernel.h](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/master/include/orbis/libkernel.h).

## Escopo

Implementar o NID no perfil PS4 e preencher `OrbisKernelModuleInfoEx` com os segmentos ELF registrados na `MemorySpace`; retornar os erros de argumento e endereço inválido definidos pelo runtime. Não tratar esse símbolo como stub vazio.

## Critérios de conclusão

- O módulo, biblioteca e semântica do símbolo estão identificados com evidência do ELF/PRX ou referência técnica local.
- A resolução implementada corresponde à semântica real e tem teste de regressão.
- CTest passa 6/6, a build canônica do Limbo termina com código 0 e o runtime ultrapassa este import ou registra claramente o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
