# Meta 383 — Medir a entrega gráfica do Limbo

## Objetivo

Registrar no resumo do runtime se existe janela nativa e quantas submissões, draws e flips ocorreram antes de o Limbo encerrar.

## Evidência

- Meta 382 localizou o encerramento normal no callback de saída `guest_pc=0x38AF4B`; o processo retorna RAX=0.
- O runtime registra `sceVideoOutOpen`, `sceVideoOutSetBufferAttribute` e `sceVideoOutAddFlipEvent`, mas não confirma primeiro frame.
- Ainda não há contadores de janela, submissão GNM, draw ou flip no resumo de saída.

## Critérios

- Expor janela ativa, buffers submetidos, pacotes, draws e flips no resumo de saída.
- Testar a emissão do diagnóstico, passar CTest, regenerar/compilar uma vez a build canônica e executar o Limbo.
- Usar os contadores para abrir a próxima meta de correção gráfica; não declarar frame sem evidência direta.
