# Meta 30 — Suporte a `rep movsb` / `rep stosb` e Operações de String x86-64 no Lifter

## Objetivo
Implementar a decodificação e emissão C++ para instruções de string com prefixo `REP` (`0xF3 0xA4` `rep movsb`, `0xF3 0xAA` `rep stosb`, `0xF3 0xA5`/`0xAB` quando aplicável) no módulo `lifter`, operando diretamente sobre `MemorySpace` e os registradores `rdi`, `rsi`, `rcx`, `rax` e flag `DF` (`rflags`).

## Escopo Técnico
1. **Decodificador x86-64 (`src/lifter/x86_decoder.cpp`):**
   - Reconhecer o prefixo `0xF3` (`REP`/`REPE`) seguido de `0xA4` (`movsb`) e `0xAA` (`stosb`), registrando mnemônicos dedicados (`rep_movsb`, `rep_stosb`) na representação decodificada.
2. **Emissor C++ (`src/lifter/cpp_emitter.cpp`):**
   - Emitir blocos seguros que respeitam `rcx` e `MemorySpace` (cópia/preenchimento em loop ou bloco usando `mem.read_bytes`/`mem.write_bytes`), zerando `rcx` e avançando `rdi`/`rsi` conforme o tamanho transferido.
3. **Testes Unitários (`tests/test_recomp.cpp`):**
   - Testar decodificação e emissão de `rep movsb` e `rep stosb`, além da execução recompilada em `MemorySpace`.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
