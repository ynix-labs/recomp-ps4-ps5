# Meta 275 — Ponteiro de string em `strcmp` no bootstrap do Limbo

## Objetivo
Rastrear a origem do ponteiro inválido que chega a `strcmp` durante o bootstrap do Limbo.

## Evidência
- O build após resolver `_Znam` avança além do import pendente e falha ao ler `0x2E666C652D646C2F`, bytes little-endian de `/ld-elf.`.
- GDB parou em `scec_strcmp`, chamado por `sub_1843A0` → `sub_1855D0` → `sub_185570` → `sub_189720`.
- Na captura, o segundo argumento de `strcmp` contém os bytes do literal em vez de um endereço válido. `sub_352AA0` retorna `8` no caminho observado, antes de esse valor ser usado como base de uma leitura.

## Escopo
- Confirmar se o valor `8` é um iterador sentinela válido ou resultado incorreto do lookup.
- Rastrear a inicialização do objeto e os argumentos de `sub_352AA0` no ELF e no código emitido.
- Corrigir a causa comprovada, adicionar teste, rodar CTest, recompilar e executar o Limbo.

## Critério de conclusão
`strcmp` recebe ponteiros válidos nesse caminho, os testes passam e o runtime avança além do bloqueio atual.
