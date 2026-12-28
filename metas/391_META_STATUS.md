# Status — Meta 391

## Estado: Em andamento

- [x] Mapear o aviso para `sub_219BE0`, callsite guest `0x219D90`.
- [x] Mapear o chamador imediato em `0x1B8F89` e a chamada anterior ao carregador `sub_18CD70` em `0x1B8F52`.
- [ ] Corrigir a incompatibilidade entre o shader binário e o programa esperado.
- [ ] Passar CTest e compilar a build canônica do Limbo.
- [ ] Executar o Limbo e verificar submissões GNM e flips.
- [ ] Atualizar documentação e publicar a meta no GitHub.

## Medição inicial

- Buffer registration: `guest_pc=0x1B8244`, handle `1`, três buffers, retorno `0`.
- GNM submits: nenhum observado em 30 segundos.
- VideoOut flips: nenhum observado em 30 segundos.
- O texto de erro existe no ELF original; ainda sem primeiro frame.
- A origem do buffer e de seu comprimento foi transferida para investigação focada na Meta 392.
