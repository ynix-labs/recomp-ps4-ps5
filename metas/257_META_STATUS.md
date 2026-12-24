# Status — Meta 257

## Estado: Em andamento

### Linha de base medida

- PS4: 13.239 funções; 43.653 bytes desconhecidos de 6.292.253; execução parou em `WslcK1FQcGI#p#n` no endereço `0x1C60DB8`.
- PS5: 20.480 funções; 170.883 bytes desconhecidos de 9.648.533; execução parou em `0xffffffffd3ae5aa0`, caller RVA `0x441f32`, size 1.
- O import PS4 aparece como `missing` na ferramenta `list_imports.py`.

### PS4

- [ ] Identificar o módulo e o símbolo do NID `WslcK1FQcGI#p#n`.
- [ ] Implementar ou mapear o import e validar que a execução ultrapassa `0x1C60DB8`.

### PS5

- [ ] Rastrear o valor de base usado por `sub_7c3f20` antes da leitura inválida de 1 byte.
- [ ] Corrigir a causa e validar que o runtime ultrapassa `0xffffffffd3ae5aa0`.
