# Meta 395 — Preservar SIB em leituras MOVZX do Limbo

## Objetivo

Corrigir o decoder/emissor para preservar o índice SIB em `MOVZX` de memória e eliminar os valores incorretos que faziam o parser do shader do Limbo calcular um tamanho de programa inválido.

## Evidências iniciais

- O registro 1352 corresponde a `derived/ps4/data/shaders/fixedfunction.fxFixedFunction2DUVVS.d`, tem hash `0x479D7518`, offset lógico `0x12472CE` e tamanho `0x270` (624 bytes).
- A execução atual reproduz `shaderBinarySize 624` contra `Program size 8720` em `guest_pc=0x219D90`.
- O binário em `0x219C93`, `0x219C9B` e `0x219CA5` usa `MOVZX` com bytes SIB que endereçam `[rcx+rsi+0x34]`, `[rcx+rsi+0x35]` e `[rcx+rsi+0x36]`.
- O decoder antigo guardava somente `rcx` nessas instruções; o código gerado lia endereços sem `rsi`. Leituras MOV vizinhas preservavam o índice.
- Os bytes vieram do ELF SELF real por `BinaryLoader` e foram decodificados diretamente com `X86Lifter::decode_one`.

## Critérios

- Usar a mesma análise de operando SIB para MOVZX de memória, incluindo índice, escala, base e deslocamento.
- Emitir o endereço efetivo completo em C++.
- Cobrir os casos do Limbo em teste de decoder/emissor.
- Passar CTest, compilar a build canônica, regenerar o Limbo e medir o runtime.
- Atualizar documentação e publicar no GitHub.

## Limite

Resolver esse parser não conclui o primeiro frame; a entrega gráfica precisa ser confirmada por flip observado.
