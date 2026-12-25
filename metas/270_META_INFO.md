# Meta 270 — Ponteiro de string inválido no startup do Limbo

## Objetivo
Corrigir a origem do argumento inválido encaminhado a `scec_strlen` durante o startup do Limbo, tratando a tabela vazia/sem base em `sub_189720` antes de ler o endereço guest zero.

## Evidência
- Após a Meta 269, a execução passa por `0x193049` e pelo fallthrough `0x19304B`.
- O novo erro é uma leitura de 1 byte em `0x6365786562696C2F` (bytes ASCII `/libexec`).
- O GDB mostra a pilha `scec_strlen` → `sub_38afb0` → `sub_1841d0` → `sub_183d70` → `sub_185570` → `sub_189720`.
- No breakpoint de entrada de `sub_189720`, `RSI=0x156E868` aponta para uma estrutura cujo primeiro qword é zero; a rotina o usa como base da tabela e lê `[0 + índice*48]`.
- Como o runtime mapeia um segmento do ELF no endereço guest zero, essa leitura retorna os bytes ASCII `/libexec`; o valor é então passado como ponteiro para `scec_strlen`.

## Escopo
- Validar a condição de tabela vazia na sequência `sub_188720` → `sub_189720` e o estado esperado do objeto em `0x156E868`.
- Corrigir a inicialização ou o tratamento da tabela antes da leitura em `0x189757–0x189761`.
- Adicionar teste unitário direcionado, passar CTest, regenerar/recompilar e executar Limbo.
