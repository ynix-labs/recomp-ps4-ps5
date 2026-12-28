# Status — Meta 385

## Estado: Em andamento

- [x] Confirmar janela ativa e zero submissões gráficas.
- [x] Confirmar saída normal do processo guest com RAX=0.
- [ ] Isolar a condição de retorno do main antes de `sceGnmSubmitCommandBuffers`.
- [ ] Validar testes, build canônica e runtime.
- [ ] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- `window=1 submits=0 packets=0 draws=0 flips=0`; RAX=0; `guest_pc` final `0x38AF4B`.
- Primeiro frame: não confirmado.
