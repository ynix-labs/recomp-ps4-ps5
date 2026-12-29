# Status — Meta 454

## Estado: Em andamento

- [x] Identificar o objeto e os slots consultados pelos dispatches próximos.
- [ ] Emitir diagnóstico da vtable no dispatch em `0x37992`.
- [ ] Adicionar teste unitário e passar CTest.
- [ ] Gerar/compilar a build canônica e executar Limbo para capturar os slots.
- [ ] Validar os endereços da tabela e atualizar documentação/Publicar no GitHub.

## Medição inicial

- Meta 453: CTest 6/6; build canônica código 0; runtime passou por `0x379F6 → 0x3A900`.
- Novo bloqueio observado em `0x37992 → 0x3A530`; preflight incompleto após 25 instruções.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
