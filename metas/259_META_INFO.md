# Meta 259 — Leitura por ponteiro inválido no PS4 e fluxo sobreposto no PS5

- **PS4:** corrigir a cadeia de ponteiros em `sub_239a5b0` que tenta ler `0x3129D799`, avançando a inicialização além do acesso em `0x239A5E4`.
- **PS5:** corrigir o fluxo de instruções sobrepostas em `sub_7c3f20` ao redor de `0x7C55AE–0x7C55B4`, que gera uma leitura RIP-relative inválida em `0x497C55BB`.
- Adicionar testes para as causas, rodar CTest e validar os runtimes PS4 e PS5 em sequência nos diretórios de build existentes.
