# Meta 256 — Continuidade de execução cross-gen

- **PS4:** decodificar e emitir `VANDPS xmm, xmm, [rip+disp32]` em `0xA01826`, preservando o alinhamento e o destino de memória; recompilar e medir o novo bloqueio de runtime.
- **PS5:** preservar `RSP`, `RBX`, `RBP` e `R12`–`R15` ao retornar de chamadas estáticas diretas e indiretas por memória, evitando corrupção do contexto em cadeias de retorno/jump; recompilar e medir o novo bloqueio de runtime.
- Cobrir os dois comportamentos com testes, manter build principal e CTest verdes e validar os jogos um por vez nos diretórios `work/PS4/.../build` e `work/PS5/.../build` existentes.
