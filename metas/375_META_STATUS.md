# Status — Meta 375

## Estado: Substituída pela Meta 376

- [x] Revisar a evidência original de `catch throw`.
- [x] Corrigir o diagnóstico: o evento capturado em `MemorySpace::translate` não prova uma escrita fatal.
- [x] Abrir a Meta 376 a partir do `SIGSEGV` real e da recursão observada.

## Medição inicial

- Cobertura: 609.272/611.704 instruções (99,6024%), 2.432 desconhecidas; 149/547 NIDs resolvidos.
- CTest: 6/6 aprovados.
- Build canônica Limbo: código 0.
- Runtime: duas chamadas de `sceKernelDebugRaiseException`, depois código `0xC00000FD`.
- GDB: `catch throw` parou em uma exceção de `MemorySpace::translate` durante `MemorySpace::write_bytes`, mas não mostrou que essa exceção encerrava o processo.
- GDB com `SIGSEGV` interrompido: pilha recursiva em `sub_192d00`; a investigação corrigida está na Meta 376.
- Ainda sem primeiro frame.
