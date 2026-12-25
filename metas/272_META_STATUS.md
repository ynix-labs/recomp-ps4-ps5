# Status — Meta 272

## Estado: Concluída (100%)

## Checklist
- [x] Confirmar que o erro persiste com os assets locais montados.
- [x] Confirmar que `data.pak` não muda o bloqueio.
- [x] Capturar os bytes do ELF em `0x18580B`: `C6 04 08 00` (`mov byte ptr [rax+rcx], 0`).
- [x] Preservar o índice SIB na decodificação/emissão de `MOV r/m, imm`.
- [x] Adicionar teste regressivo para o endereçamento base + índice.
- [x] Passar as seis suítes CTest (6/6).
- [x] Regenerar/recompilar o Limbo com `data.pak` e executar; registrar o próximo bloqueio.

## Resultado
- O código gerado para `0x18580B` agora grava em `[RAX+RCX]`, preservando o SIB.
- O build nativo do Limbo foi regenerado com os assets e compilou.
- A execução ainda não chega ao primeiro frame. A próxima falha observada durante o startup está na inicialização de memória direta (`sub_199180`); sem GDB, o runtime ainda reporta leitura inválida do literal `/libexec`.
- O primeiro frame continua pendente e será acompanhado em metas seguintes.
