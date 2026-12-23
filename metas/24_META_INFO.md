# Meta 24 — Info: Despacho Dinâmico em `call reg` via Tabela de Funções

> Índice: [Metas](README.md) | Status: [24_META_STATUS](24_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Conectar o opcode `OpKind::CallReg` (chamadas indiretas por registrador, muito comuns em *vtables* C++ e *callbacks* de jogos PS4) à tabela de funções registradas no `SyncManager`, permitindo que `call rax` / `call rcx` invoque dinamicamente a função recompilada correspondente em tempo de execução.

## Escopo Planejado
- Atualização da emissão de `OpKind::CallReg` no `CppEmitter` para consultar `SyncManager::instance().find_function(ctx.regs[dst_reg])`.
- Log de aviso no `RuntimeLogger` caso o ponteiro de função não esteja registrado.
- Testes automatizados no `recomp_tests` e `e2e_pipeline_tests`.
