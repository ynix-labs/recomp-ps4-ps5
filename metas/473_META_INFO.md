# Meta 473 — Resolver `sceGnmSubmitAndFlipCommandBuffers`

## Objetivo

Mapear o NID `xbxNatawohc` e encaminhar submissão GNM e flip do Limbo para as rotinas existentes de GPU/VideoOut.

## Medição

- A Meta 472 registrou `0x1B7DA0` como seed; build canônica e CTest passaram, e runtime removeu o alvo indireto pendente.
- O novo bloqueio é `Unresolved import xbxNatawohc#f#f` em `0x5119B8`.
- A tabela pública de NIDs identifica `xbxNatawohc` como `sceGnmSubmitAndFlipCommandBuffers`, com os cinco primeiros parâmetros de command buffers e os argumentos de VideoOut/flip seguintes.
- O runtime já registra buffers de vídeo e o HLE existente processa `sceGnmSubmitCommandBuffers` e `sceVideoOutSubmitFlip` separadamente.

## Critérios

- Registrar NID e símbolo no perfil Orbis PS4.
- Implementar o encaminhamento de submit e flip reutilizando os handlers existentes, respeitando a ABI System V e os argumentos na pilha.
- Adicionar teste de resolver e regressão do handler; CTest 6/6.
- Gerar/compilar a build canônica, executar o Limbo e registrar se há submit, flip ou primeiro frame.
- Atualizar docs e publicar antes da próxima meta.

## Resultado

- `xbxNatawohc` foi registrado como `sceGnmSubmitAndFlipCommandBuffers` no perfil PS4.
- Handler usa `sceGnmSubmitCommandBuffers` e `sceVideoOutSubmitFlip`, lendo buffer, modo e argumento de flip da pilha conforme a ABI System V.
- Build do recompilador e CTest passaram 6/6. Build canônica `limbo: 0`.
- Runtime chamou o handler com `handle=1`, `buffer=0`, `mode=1`, `arg=1`, retornou 0 e avançou até `yvZ73uQUqrk#f#f` em `0x511A10`. Ainda sem frame confirmado.
