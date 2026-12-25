# Meta 270 — Ponteiro de string inválido no startup do Limbo

## Objetivo
Corrigir o ponteiro de string encaminhado a `scec_strlen` durante o startup do Limbo, que atualmente tenta ler o valor ASCII de `/libexec` como se fosse um endereço guest.

## Evidência
- Após a Meta 269, a execução passa por `0x193049` e pelo fallthrough `0x19304B`.
- O novo erro é uma leitura de 1 byte em `0x6365786562696C2F` (bytes ASCII `/libexec`).
- O GDB mostra a pilha `scec_strlen` → `sub_38afb0` → `sub_1841d0` → `sub_183d70` → `sub_185570` → `sub_189720`.
- Em `sub_189720`, o valor usado como argumento de string é carregado da entrada de uma tabela guest antes de `sub_185570` calcular seu hash. A origem/codificação desse ponteiro precisa ser corrigida antes da leitura.

## Escopo
- Inspecionar a entrada e a origem do argumento guest nos pontos `0x189757–0x189761`.
- Corrigir somente a carga/representação que transforma os bytes `/libexec` em endereço.
- Adicionar teste unitário direcionado, passar CTest, regenerar/recompilar e executar Limbo.
