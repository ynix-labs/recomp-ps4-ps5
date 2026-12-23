# Meta 49 — Operações Atômicas e Troca x86-64 (`xchg`, `cmpxchg`, prefixo `lock`)

## Objetivo
Implementar a decodificação e emissão C++ para instruções de troca e comparação-e-troca (`0x87` `xchg r, r`, `0x90..0x97` `xchg rax, r`, `0x0F 0xB1` `cmpxchg r, r`, além de ignorar com segurança o prefixo `0xF0` `lock`), essenciais para *spinlocks*, contadores de referência e sincronização *lock-free* em jogos PS4 multithread.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `XchgRegReg` e `CmpxchgRegReg`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Reconhecer prefixo `0xF0` (`LOCK`) na leitura de prefixos, `0x87` (`xchg`), `0x91..0x97` (`xchg rax, r`) e `0x0F 0xB1` (`cmpxchg r, r`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir troca de registradores (`std::swap`) e `cmpxchg` (comparando `rax` com `dst`, atualizando `ctx.zf` e escrevendo `src` em `dst` ou carregando `dst` em `rax`).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `xchg` e `cmpxchg`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
