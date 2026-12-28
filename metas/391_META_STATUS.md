# Status — Meta 391

## Estado: Em andamento

- [ ] Mapear o aviso e o callsite guest no ELF do Limbo.
- [ ] Corrigir a incompatibilidade entre o shader binário e o programa esperado.
- [ ] Passar CTest e compilar a build canônica do Limbo.
- [ ] Executar o Limbo e verificar submissões GNM e flips.
- [ ] Atualizar documentação e publicar a meta no GitHub.

## Medição inicial

- Buffer registration: `guest_pc=0x1B8244`, handle `1`, três buffers, retorno `0`.
- GNM submits: nenhum observado em 30 segundos.
- VideoOut flips: nenhum observado em 30 segundos.
- O texto de erro existe no ELF original; ainda sem primeiro frame.
