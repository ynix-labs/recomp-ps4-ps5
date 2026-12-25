# Meta 275 — Ponteiro de string em `strcmp` no bootstrap do Limbo

## Objetivo
Rastrear a origem do ponteiro inválido que chega a `strcmp` durante o bootstrap do Limbo.

## Evidência
- O build após resolver `_Znam` avança além do import pendente e falha ao ler `0x2E666C652D646C2F`, bytes little-endian de `/ld-elf.`.
- GDB parou em `scec_strcmp`, chamado por `sub_1843A0` → `sub_1855D0` → `sub_185570` → `sub_189720`.
- Na captura, o segundo argumento de `strcmp` contém os bytes do literal em vez de um endereço válido. `sub_352AA0` retorna `8` no caminho observado, antes de esse valor ser usado como base de uma leitura.
- A análise do código gerado revelou que `LEA edx,[rax*4]` em `0x352D5E` consumia só ModRM+SIB e deixava o `disp32` ser decodificado como instruções seguintes. A correção consome os 4 bytes; o teste confirma tamanho 7 e expressão `RAX*4`.
- Após regenerar/recompilar com a correção completa, o processo permaneceu ativo por mais de 100 s de CPU sem erro fatal em stderr, mas não criou janela gráfica; a pilha amostrada ficou em `sub_2ed090` → `sub_2ecf00` → inicialização do runtime.

## Escopo
- [x] Confirmar que o código gerado de `sub_352d30` perdia o `disp32` do SIB sem base e desalinhava as instruções posteriores.
- [x] Corrigir o consumo do deslocamento e adicionar regressão com tamanho/expressão esperados.
- [x] Rodar CTest e recompilar o Limbo; o processo não encerra mais no erro anterior durante o ensaio de 90 s.
- [ ] Confirmar que `strcmp` recebe ponteiros válidos e que o bootstrap chega à criação da janela.

## Critério de conclusão
`strcmp` recebe ponteiros válidos nesse caminho, os testes passam e o runtime avança além do bloqueio atual.
