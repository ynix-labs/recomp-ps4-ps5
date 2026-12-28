# Status — Meta 390

## Estado: Concluída (100%)

- [x] Instrumentar registro de buffers e submissões GNM com guest PC e parâmetros.
- [x] Registrar o contador de flips após submissão.
- [x] Passar CTest 6/6, recompilar e executar o Limbo.
- [x] Atualizar docs e abrir a Meta 391 antes da publicação.

## Medição inicial

- Esperas e sinais de semáforo estão mapeados pela Meta 389.
- Buffer registration executado em `guest_pc=0x1B8244`: handle `1`, três buffers, retorno `0`.
- Em 30 segundos, não houve submissão GNM nem chamada de flip.
- A mensagem `shaderBinarySize 624 is not equal to Program size 8720` aparece no ELF original no offset `0x3D9DB7`.
- Timeout do harness: `124`; primeiro frame não confirmado.
- Primeiro frame: não confirmado.
