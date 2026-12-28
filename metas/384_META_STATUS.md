# Status — Meta 384

## Estado: Concluída (100%)

- [x] Confirmar que o caminho atual não ativa janela nem envia comandos gráficos.
- [x] Ligar `sceVideoOutOpen` à janela nativa Win32 e mostrá-la.
- [x] Corrigir o `WM_QUIT` residual no fechamento programático da janela.
- [x] CTest 6/6, build canônica concluída e runtime executado.
- [x] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- Janela: inativa; submissões: 0; pacotes: 0; draws: 0; flips: 0.
- Primeiro frame: não confirmado.
- Execução medida: `window=1 submits=0 packets=0 draws=0 flips=0`; encerra em `guest_pc=0x38AF4B`, RAX=0. Janela criada, sem frame enviado.
