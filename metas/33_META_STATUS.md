# Status — Meta 33

## Estado: Pendente

## Checklist
- [ ] Adicionar `OpKind::JmpRipRelMem` em `op_kind.hpp`.
- [ ] Decodificar `0xFF 0x25 <disp32>` (`jmp qword ptr [rip + disp32]`) no `X86Lifter`.
- [ ] Emitir despacho direto/dinâmico no `CppEmitter`.
- [ ] Adicionar testes no `test_recomp.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
