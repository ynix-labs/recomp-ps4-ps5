# Status — Meta 259

## Estado: Em andamento

### Linha de base medida após a Meta 258

- PS4: 13.239 funções; 43.610 instruções desconhecidas; 220/830 imports resolvidos. Build concluído; runtime falha em leitura de `0x3129D799` em `sub_239a5b0`, caller guest `0x239A5E4`, a partir do caminho `sub_2393560`.
- PS5: 20.480 funções; 167.101 instruções desconhecidas; 219/664 imports resolvidos. Build concluído; runtime passou da escrita anterior e falha em leitura de um byte em `0x497C55BB`, dentro de `sub_7c3f20`.

### PS4

- [ ] Seguir `R15=[RSI+8]` e a leitura em `[R15+8]+0x19` até encontrar a origem do valor inválido; corrigir a inicialização ou o fluxo que produz o ponteiro.

### PS5

- [ ] Corrigir o decode/fluxo sobreposto próximo a `0x7C55AE–0x7C55B4`. O C++ gerado inclui bytes `0x7C55AE/AF` como desconhecidos e executa `test` em `0x7C55B4`, calculando o alvo inválido `0x497C55BB`.
- [ ] Adicionar teste que cobre os limites de instrução e o caminho condicional em torno de `0x7C55B3`.

### Validação inicial

- `ctest --test-dir build --output-on-failure`: 6/6 testes passaram após as alterações da Meta 258.
- PS4 e PS5 foram executados individualmente; os bloqueios acima são as novas linhas de base.
- Builds dos jogos: PS4 e PS5 concluídos; manter apenas um alvo de build ativo por vez.
