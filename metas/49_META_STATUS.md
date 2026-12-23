# Status — Meta 49

## Estado: Concluída (100%)

## Checklist
- [x] Reconhecer prefixo `0xF0` (`lock`) e adicionar `XchgRegReg` / `CmpxchgRegReg` em `OpKind`.
- [x] Decodificar `0x87`, `0x91..0x97` (`xchg`) e `0x0F 0xB1` (`cmpxchg`) no `X86Lifter`.
- [x] Emitir `xchg` e `cmpxchg` (32/64 bits com atualização de `ctx.zf`) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
