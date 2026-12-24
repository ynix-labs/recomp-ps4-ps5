# Status — Meta 255

## Estado: Em andamento

### PS4

- [ ] Identificar o nome e a biblioteca do NID ausente `2Tb92quprl0#p#n` em `0x1C60908`.
- [ ] Implementar e testar o handler HLE apropriado, mantendo build PS4 verde.

### PS5

- [ ] Isolar a origem de `0x48535641e5890019` no caminho `sub_16afd20` → `sub_1c31480` → `sub_2b96af0` → `sub_2b9da30`.
- [ ] Corrigir a causa e validar que a execução ultrapassa o acesso inválido.

### Linha de base

- CTest: 6/6 aprovado após as alterações da Meta 254.
- PS5: build compilado; execução saiu com código 1 após carregar PS5Util e Il2CppUserAssemblies.
- PS4: build compilado; execução saiu com código 1 no import não resolvido.
- Cobertura atual contra os snapshots: PS5 98,2183% (+2,9113 pontos); PS4 99,2941% (+4,1704 pontos).
- Gate aprovado para a amostra PS4 `0x392e56` e sem regressão nos dois relatórios.
