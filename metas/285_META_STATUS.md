# Status — Meta 285

## Estado: Concluída (100%)

## Checklist
- [x] Capturar registradores guest e bytes na origem da leitura inválida.
- [x] Identificar `0D 00 40 92 00` como `OR EAX, 0x924000`.
- [x] Implementar o encoding acumulador `OR EAX/RAX, imm32`.
- [x] Adicionar teste de decodificação, comprimento e código emitido.
- [x] CTest completo passou: 6/6.
- [x] Regenerar e compilar o executável canônico do Limbo.
- [x] Executar Limbo: passou de `0x2257E2`; o próximo estado voltou a apontar para `0x362D40`, com destinos `0x2E7830` e `0x1BA0C0` sem registro.
- [x] Incluir `0x2E7830` e `0x1BA0C0` e executar novamente; a falha em `0x362D40` persiste, com destinos novos `0x2134EF`, `0x213B2C`, `0x1B9E50` e `0x1B9DC0`.
- [x] Incluir os quatro novos destinos e executar outra vez; surgiram `0x21330E` e `0x2E79C0`, e `0x362D40` continua sendo o bloqueio.
- [x] Gerar todos os destinos observados; o resumo final registrou zero alvos indiretos sem registro.
- [x] Registrar o próximo bloqueio: leitura inválida de `0x4800044889E8C030` em `0x362D40`; encaminhada à Meta 286.
- [x] Atualizar o resumo do projeto e publicar no GitHub.

## Resultado atual
O bloqueio anterior em `0x2257E2` foi atribuído à falta do encoding `OR EAX, imm32`, e não a um ponteiro guest produzido pelo jogo. O decoder foi corrigido e a validação unitária passou; Limbo avançou até a leitura inválida em `0x362D40`, sem alvos indiretos sem registro.
