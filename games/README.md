# Jogos e Exemplos de Recompilação

Esta pasta organiza os jogos de entrada e os artefatos de compilação gerados pelo `ps4recomp`:

- **`build/`**: Diretório de saída para compilação nativa dos jogos recompilados.
- **`examples/`**:
  - **`sem_divisao/Limbo/`**: Contém o pacote `Limbo.pkg` (copiado de `Downloads`) para testar a recompilação e execução direta sem empacotamento/divisão `.pak` até o jogo funcionar 100%.
  - **`com_divisao/`**: Reservado para gerar a versão final dividida/empacotada (`.exe` + `.pak` criptografado) somente após a validação completa em `sem_divisao/`.
