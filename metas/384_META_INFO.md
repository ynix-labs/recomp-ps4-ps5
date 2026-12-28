# Meta 384 — Abrir uma janela nativa no VideoOut do Limbo

## Objetivo

Ativar e mostrar a janela Win32 do runtime quando o Limbo abre o dispositivo `sceVideoOutOpen`.

## Evidência

- Meta 383 mediu `window=0 submits=0 packets=0 draws=0 flips=0` no encerramento.
- O HLE de `sceVideoOutOpen` apenas cria um handle; `VideoOutDevice::enable_window_mode` existe, mas não é chamado pelo fluxo de saída de vídeo.
- Ainda não há primeiro frame confirmado.

## Critérios

- Criar e mostrar a janela nativa ao abrir o VideoOut PS4, sem falhar o handle guest em plataformas sem Win32.
- Testar a ativação, passar CTest, regenerar/compilar uma vez a build canônica e executar o Limbo.
- Registrar se a janela abre e se a execução chega a submissões/draws/flips; não declarar frame apenas pela janela.
