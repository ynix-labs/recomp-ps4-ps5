# Status — Meta 240

## Estado: Concluída (100%)

- PS4: mapeados operator new/delete para o heap do runtime. A inicialização real avançou até uma leitura de ponteiro inválido em `sub_239a5b0`.
- PS5: corrigidos a descoberta do callback de execução única, seu contexto e operações vetoriais e de byte usadas pelo inicializador. A inicialização avançou até `sub_7beb90`, onde ocorre uma nova leitura inválida.

## Validação

- CTest 6/6 aprovado e builds dos dois jogos concluídos.
- Cobertura PS4 98,6259%, PS5 96,0796%.
- Ambos os executáveis ainda encerram com erro de memória durante a inicialização. Os novos pontos serão investigados na próxima meta.
