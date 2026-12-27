# Status — Meta 348

## Estado: Em andamento

## Checklist
- [ ] Instrumentar o ponto `0x318c5` para capturar o ponteiro-base e o objeto que o contém.
- [ ] Rastrear a origem do valor `0xffffffffdddddddd` e identificar a causa raiz.
- [ ] Corrigir a causa mínima e adicionar teste direcionado quando aplicável.
- [ ] Rodar build, CTest, cobertura e Limbo; registrar o resultado e publicar no GitHub.

## Evidência inicial
O último runtime relatou leitura em `0xffffffffddddde3d` em `guest_pc=0x318c5`, dentro de `sub_31880`, durante leitura de um slot de vtable no deslocamento `+0x60`. O ponteiro-base calculado é `0xffffffffdddddddd`; a origem ainda não foi estabelecida.
