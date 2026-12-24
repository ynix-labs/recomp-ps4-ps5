# Meta 254 — IMUL no PS4 e funções longas no PS5

- PS4: implementar `IMUL r, r/m` (`0F AF`) com operandos em registrador e memória, a partir da amostra em `0x392e56`.
- PS5: corrigir o limite de 4.096 instruções que truncava `sub_2b96af0`; o código gerado terminava no meio da função e retornava com `RBP` incorreto, levando a um falso diagnóstico de canário em `sub_16afd20`.
- PS5: permitir até 16.384 instruções por percurso, parar em prólogos de funções adjacentes e impedir a emissão de qualquer percurso que ainda alcance o limite sem terminar.
- PS4: manter a correção de `IMUL r, r/m` (`0F AF`) e registrar o próximo bloqueio do caminho inicial sem atribuí-lo a essa instrução.
- Validar semântica, CTest e gate. Gerar e compilar PS4 e PS5 em sequência, um alvo por vez, e executar cada um isoladamente.
- Registrar se a inicialização do PS5 ultrapassa a verificação de canário e se algum alvo chega a abrir janela ou apresentar primeiro frame.
