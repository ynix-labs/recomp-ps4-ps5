# Status — Meta 210

## Estado: Concluída (100%)

- [x] Implementar `--preflight` para verificar blocos alcançáveis no ELF.
- [x] Testar decodificação, instruções desconhecidas e limite de trabalho.
- [x] Compilar a ferramenta e executar ctest, 5/5 suítes.
- [x] Verificar os ELF e executar os binários existentes.

## Resultados
O callback PS5 em 0x13A8C10 apresenta a primeira instrução desconhecida em 0x13A9224. Os pontos de entrada PS4 e PS5 apresentam bytes de UD2 após 24 instruções. O preflight verifica apenas a decodificação e o fluxo direto dentro do segmento. Chamadas e saltos indiretos exigem validação em execução.

Os binários dos jogos permanecem os da Meta 209, pois esta meta acrescenta diagnóstico sem alterar a emissão. PS4 encerra com código 1 e PS5 falha na inicialização.
