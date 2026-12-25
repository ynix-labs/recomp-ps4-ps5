# Status — Meta 275

## Estado: Em andamento

## Checklist
- [x] Capturar a comparação que recebe `/ld-elf.` como valor de ponteiro.
- [x] Identificar a cadeia `sub_189720` → `sub_185570` → `sub_1855D0` → `strcmp`.
- [ ] Determinar por que `sub_352AA0` retorna `8` nesse caminho.
- [ ] Corrigir a causa raiz com teste regressivo.
- [ ] Passar CTest, recompilar o Limbo e executar novamente.
