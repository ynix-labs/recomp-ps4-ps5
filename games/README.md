# Jogos e Exemplos de Recompilação

Esta pasta organiza os pacotes de entrada e os diretórios de compilação do `ps4recomp`:

- **`examples/`**: Armazena os pacotes `.pkg` originais de entrada (ex.: `Limbo.pkg`).
- **`build/`**:
  - **`standalone/`**: Ambiente de build e teste direto (arquivos extraídos sem empacotamento `.pak`) para validar a execução completa do jogo.
  - **`packaged/`**: Build de distribuição final (`.exe` nativo + container `.pak` criptografado), gerado após a validação em `standalone/`.

> **Regra de Build:** Utilizar sempre um único diretório de build por jogo (evitando múltiplos diretórios paralelos e mantendo no máximo 1 referência anterior quando necessário).
