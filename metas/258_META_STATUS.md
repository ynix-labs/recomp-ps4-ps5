# Status — Meta 258

## Estado: Em andamento

### Linha de base medida após a Meta 257

- PS4: 13.239 funções; 43.610 instruções desconhecidas; 220/830 imports resolvidos. Runtime passou do import `WslcK1FQcGI#p#n` e parou numa leitura de 4 bytes em `0xffffffffffffff8d`, caller host RVA `0x29DFB1`.
- PS5: 20.480 funções; 167.101 instruções desconhecidas; 219/664 imports resolvidos. Runtime passou da leitura anterior em `0xffffffffd3ae5aa0` e parou numa escrita em `0xffffffff2c4800c8`.

### PS4

- [ ] Identificar por que `sub_7a1c40` retorna `RAX=0` no caminho chamado por `sub_127ae70`.
- [ ] Corrigir a causa e avançar além de `0x127B0F1`.

### PS5

- [ ] Mapear a escrita inválida de `sub_7c3f20` ao endereço guest e aos registradores usados.
- [ ] Corrigir a origem do endereço e avançar além da escrita `0xffffffff2c4800c8`.
