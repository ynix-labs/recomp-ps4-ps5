# Meta 254 — IMUL no PS4 e canário de pilha no PS5

- PS4: implementar `IMUL r, r/m` (`0F AF`) com operandos em registrador e memória, a partir da amostra em `0x392e56`.
- PS5: corrigir as lacunas de instrução encontradas no caminho que termina em `__stack_chk_fail`, começando por `ADD RAX, imm32` (`REX.W + 05`) em `0x16afe8f` e `SUB AL, R15B` (`44 28 F8`) em `sub_aec730`.
- Validar semântica, CTest e gate. Gerar e compilar PS4 e PS5 em sequência, um alvo por vez, e executar cada um isoladamente.
- Registrar se a inicialização do PS5 ultrapassa a verificação de canário e se algum alvo chega a abrir janela ou apresentar primeiro frame.
