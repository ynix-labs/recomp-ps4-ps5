# Status — Meta 256

## Estado: Em andamento

### PS4

- [ ] Isolar a leitura em `0xffffffffffffffd5` que ocorre após `[WARN][Vtable] Alvo de vtable não registrado`.
- [ ] Corrigir e validar o alvo da vtable e a execução PS4.

### PS5

- [ ] Localizar a função que tenta ler `0xffffffffffffff8f` depois do `DT_INIT`.
- [ ] Corrigir o estado de execução e validar avanço do runtime PS5.

### Linha de base

- Build PS5 após Meta 255: compilado; runtime carregou `PS5Util.prx` e `Il2CppUserAssemblies.prx`, depois parou em `0xffffffffffffff8f`.
- Build PS4 após Meta 255: compilado; runtime passou pelo import resolvido e parou em `0xffffffffffffffd5`.
- CTest após mudanças de código da Meta 255: 6/6 aprovado.
