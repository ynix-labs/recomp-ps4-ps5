# Status — Meta 368

## Estado: Em andamento

## Checklist

- [ ] Registrar `tZY4+SZNFhA` como `msync` no perfil PS4.
- [ ] Implementar validação de flags e cobertura do intervalo guest.
- [ ] Adicionar testes de sucesso e falhas.
- [ ] Executar CTest, compilar e executar a build canônica do Limbo.
- [ ] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Meta 367: CTest passou 6/6 e build canônica terminou com código 0.
- Runtime passou por `_is_signal_return` e parou em `msync` no slot `0x6287F8`.
- Args observados: endereço `0x5C7000`, comprimento `4096`, flags `MS_ASYNC`.
- Ainda sem primeiro frame.
