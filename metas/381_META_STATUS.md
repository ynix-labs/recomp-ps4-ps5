# Status — Meta 381

## Estado: Em andamento

- [x] Reproduzir o bloqueio seguinte após a Meta 380.
- [x] Confirmar `0x2F930` na relocação da slot `0x4F0468`.
- [ ] Registrar e validar o destino no dispatcher.
- [ ] Passar testes, cobertura, build canônica e runtime.
- [ ] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- Runtime: saída em 1,8 s com `Unresolved JmpMemDisp at 0x2B01E`.
- Destino indireto: `0x2F930`; vtable: `0x4F0450`; slot: `0x4F0468`.
- Primeiro frame: não confirmado.
