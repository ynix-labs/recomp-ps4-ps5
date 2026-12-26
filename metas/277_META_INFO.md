# Meta 277 — Logs do runtime no console do Limbo

## Objetivo
Exibir eventos e falhas do runtime do Limbo no console com UTF-8, contexto útil e retenção da janela após o encerramento.

## Escopo
- Adicionar timestamp, nível e categoria às linhas do logger.
- Configurar o console Windows para UTF-8 e expor `YNIX_LOG_LEVEL` (`TRACE`, `INFO`, `WARN`, `ERROR`).
- Incluir endereços guest nos avisos de salto/chamada indireta sem resolução.
- Registrar etapas do bootstrap e manter o console aguardando ENTER ao terminar em sessão interativa; permitir desativar com `YNIX_PAUSE_ON_EXIT=0`.
- Ao encerrar normalmente ou receber Ctrl+C/Ctrl+Break, imprimir contadores de HLE/syscalls/alvos indiretos e até cinco problemas recentes; preservar `stdout`/`stderr` para depuração.
- Em TRACE, mostrar a primeira chamada de cada função HLE e resumir as mais frequentes no fim, evitando que repetição de uma única função esconda os avisos úteis.
- Validar saída, regenerar/compilar o Limbo e conferir no console.

## Critério de conclusão
O console mostra logs legíveis em português, eventos de inicialização e endereço dos alvos indiretos; ao terminar normalmente ou por Ctrl+C, imprime resumo com contadores e até cinco problemas recentes. TRACE não repete em massa uma mesma chamada HLE. A janela permanece aberta para leitura quando iniciada interativamente.
