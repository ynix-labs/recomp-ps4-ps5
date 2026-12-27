# Status — Meta 375

## Estado: Em andamento

- [x] Meta criada a partir do rastreamento GDB de `write_bytes` em `sub_199180`.
- [ ] Capturar o endereço e `guest_pc` exatos da escrita inválida.
- [ ] Corrigir a causa e adicionar teste regressivo.
- [ ] CTest 6/6, build canônica, runtime, documentação e publicação.

## Medição inicial

- Cobertura: 609.272/611.704 instruções (99,6024%), 2.432 desconhecidas; 149/547 NIDs resolvidos.
- CTest: 6/6 aprovados.
- Build canônica Limbo: código 0.
- Runtime: duas chamadas de `sceKernelDebugRaiseException`, depois código `0xC00000FD`.
- GDB: exceção em `MemorySpace::translate` durante `MemorySpace::write_bytes`, chamada por `sub_199180` → `sub_193770` → `sub_48DB0`.
- Ainda sem primeiro frame.
