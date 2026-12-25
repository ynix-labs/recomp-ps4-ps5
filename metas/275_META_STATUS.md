# Status — Meta 275

## Estado: Em andamento

## Checklist
- [x] Capturar a comparação que recebe `/ld-elf.` como valor de ponteiro.
- [x] Identificar a cadeia `sub_189720` → `sub_185570` → `sub_1855D0` → `strcmp`.
- [x] Encontrar o desalinhamento em `sub_352d30`: a LEA SIB sem base não consumia o `disp32`.
- [x] Corrigir a decodificação, validar tamanho 7 e endereço calculado no teste.
- [x] CTest passou 6/6; geração e compilação do Limbo PS4 concluídas.
- [ ] Confirmar no runtime a correção do ponteiro e obter avanço até uma janela gráfica.

O processo não encerrou com erro fatal, mas também não exibiu primeiro frame. A pilha permaneceu no bootstrap em `sub_2ed090`; o rastreamento continua na Meta 276.
