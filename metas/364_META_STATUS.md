# Status — Meta 364

## Estado: Em andamento

## Checklist

- [x] Registrar a falha `Unresolved CallMemDisp` em `0x5C8B71` e o alvo guest `0x5C87F0`.
- [ ] Confirmar os bytes, a origem da vtable e que `0x5C87F0` é código guest válido.
- [ ] Registrar o destino no manifesto cumulativo caso a análise confirme a omissão.
- [ ] Adicionar teste de regressão e executar CTest.
- [ ] Gerar e compilar o Limbo; medir o runtime após a chamada.
- [ ] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Meta 363: build canônica código 0; CTest 6/6.
- Runtime passou pelo import `mmap` em `0x6287D0`.
- Novo bloqueio: `Unresolved CallMemDisp at 0x5C8B71`, `this=0x6342A0`, vtable `0x6342A0`, destino guest `0x5C87F0`.
- Ainda sem primeiro frame.
