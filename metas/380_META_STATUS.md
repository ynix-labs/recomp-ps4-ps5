# Status — Meta 380

## Estado: Em andamento

- [x] Reproduzir o próximo bloqueio após a correção da Meta 379.
- [x] Mapear o slot chamado em `0x2AF7C` à relocação de `0x2F8F0`.
- [ ] Confirmar a função-alvo e registrá-la no dispatcher de chamadas indiretas.
- [ ] Validar testes, cobertura, build canônica e runtime.
- [ ] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- Runtime: saída em 1,8 s com `Unresolved CallMemDisp at 0x2AF7C`.
- Destino indireto: `0x2F8F0`; vtable: `0x4F0450`; slot: `0x4F0460`.
- Primeiro frame: não confirmado.
