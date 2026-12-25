# Meta 269 — `MOV AL, [RIP+disp32]` no fallthrough do Limbo

## Objetivo
Preservar e decodificar o fallthrough `MOV AL, [RIP+disp32]` em `0x19304B`, sem desviar indevidamente para o destino tomado do `JNE` anterior.

## Evidência
- Após corrigir a emissão e inicialização de `FS:[0]` (Meta 268), o Limbo ainda falha em `sub_193020`.
- O estado no GDB mostra `RDI=0` após a leitura de `FS:[-0x20]`; o `JNE` em `0x193049` não deve entrar no bloco `0x1930AD`.
- O pré-flight iniciado em `0x193049` informa oito instruções desconhecidas a partir de `0x19304B`; os bytes começam com `8A 05 E7 8F 3D 00` (`MOV AL, [RIP+disp32]`). Sem decodificar esse fallthrough, o emissor coloca `0x1930AD` imediatamente após o `JNE` e executa o destino tomado mesmo quando a condição é falsa.

## Escopo
- Decodificar e emitir `MOV r8, [RIP+disp32]` preservando os demais bits do registrador destino.
- Preservar o fallthrough de início conhecido na recuperação de blocos.
- Adicionar testes direcionados de decodificação, emissão e recuperação do fallthrough.
- Compilar, passar CTest, regenerar/recompilar o Limbo e medir o próximo ponto de execução.
