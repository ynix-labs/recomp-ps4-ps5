# Status — Meta 258

## Estado: Em andamento

### Linha de base medida após a Meta 257

- PS4: 13.239 funções; 43.610 instruções desconhecidas; 220/830 imports resolvidos. Runtime passou do import `WslcK1FQcGI#p#n` e parou numa leitura de 4 bytes em `0xffffffffffffff8d`, caller host RVA `0x29DFB1`.
- PS5: 20.480 funções; 167.101 instruções desconhecidas; 219/664 imports resolvidos. Runtime passou da leitura anterior em `0xffffffffd3ae5aa0` e parou numa escrita em `0xffffffff2c4800c8`.

### PS4

- [x] Implementado `lock cmpxchg16b` RIP-relative em `0x127B144`, com teste de decodificação/emissão.
- [x] Build PS4 passou e o runtime avançou além do erro anterior associado ao desvio em `sub_127ae70`.
- [ ] Novo bloqueio observado em `sub_239a5b0`: leitura virtual inválida `825126681` (`0x3129D799`), caller host `1056742` (`0x102166`); falta mapear a instrução guest e corrigir a causa.

### PS5

- [x] Escrita inválida mapeada a `0x7C5154` em `sub_7c3f20`, com base em `R13` e índice derivado de `mem.read32(R13)`.
- [ ] Identificar a origem do valor `R13=16` nesse caminho e corrigir a causa, sem mascarar o acesso.
- [ ] Corrigir a origem do endereço e avançar além da escrita `0xffffffff2c4800c8`.

### Validação parcial

- `ctest --test-dir build --output-on-failure`: 6/6 testes passaram.
- O executável PS4 existente foi recompilado e executado; o bloqueio antigo foi superado, mas surgiu o novo erro descrito acima.
- O PS5 mantém o erro descrito na linha de base; a causa ainda está em investigação.
