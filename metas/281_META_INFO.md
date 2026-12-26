# Meta 281 — Loop ativo do Limbo sem janela gráfica

## Objetivo
Identificar o ponto em que a execução do Limbo permanece ativa sem abrir uma janela nem apresentar o primeiro frame, e corrigir o próximo bloqueio comprovado no bootstrap PS4.

## Estado inicial
- Após a Meta 280, o processo continua ativo e consome CPU, mas `MainWindowHandle=0`.
- O resumo do runtime registra `HLE=190`, zero syscalls desconhecidas e zero alvos indiretos sem registro.
- A geração usa os seeds `0x192D00` e `0x1936D0`; há 10.674 funções e cobertura de instruções decodificadas de 98,8425%.
- Ainda não há primeiro frame.

## Escopo
Capturar repetidamente o PC guest, thread e pilha/caminho de chamadas do processo ativo; localizar o loop ou serviço que impede a criação da janela; implementar uma correção pequena, reproduzível e coberta por teste. Manter um único diretório de build do Limbo.

## Critérios de conclusão
- Causa do estado sem janela sustentada por evidência de execução.
- Correção implementada e coberta por teste direcionado.
- CTest, geração, build e execução do Limbo concluídos com resumo final dos eventos.
- README principal, progresso, índice e status da meta atualizados; commit e push no GitHub.
