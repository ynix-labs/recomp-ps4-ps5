# Meta 153 — Decremento de refcount de exceção C++

## Objetivo
Implementar `__cxa_decrement_exception_refcount` (NID `MQFPAqQPt1s`) com decremento atômico do cabeçalho guest e destruição/liberação quando a contagem chega a zero.

## Escopo
1. Decrementar o campo `referenceCount` compatível com o layout x86-64 libc++abi.
2. Invocar o destrutor guest e liberar a exceção ao atingir zero, sem executar código guest fora do mecanismo de dispatch.
3. Testar decremento, não underflow, caminho de destruição e resolver; build, `ctest` e cobertura PS5.
