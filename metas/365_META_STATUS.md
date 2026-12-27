# Status — Meta 365

## Estado: Em andamento

## Checklist

- [x] Registrar `Unresolved JmpReg` em `0x5C8E2B` e o alvo guest `0x5C8E68`.
- [ ] Inspecionar a instrução, a origem do valor e os bytes no alvo.
- [ ] Confirmar que o destino é código guest válido omitido da recompilação.
- [ ] Adicionar `0x5C8E68` ao manifesto cumulativo, se confirmado.
- [ ] Executar CTest, regenerar/compilar Limbo e medir o runtime.
- [ ] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Meta 364: build canônica código 0; CTest 6/6.
- Runtime atravessou `0x5C8B71` após registrar `0x5C87F0` como seed.
- Novo bloqueio: `Unresolved JmpReg at 0x5C8E2B`, alvo `0x5C8E68`.
- Ainda sem primeiro frame.
