# Status — Meta 367

## Estado: Em andamento

## Checklist

- [ ] Registrar o NID `crb5j7mkk1c` como `_is_signal_return` no perfil PS4.
- [ ] Implementar retorno zero enquanto não há trampoline de sinal guest.
- [ ] Adicionar teste do NID e do valor de retorno.
- [ ] Executar CTest, compilar e executar a build canônica do Limbo.
- [ ] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Meta 366: CTest passou 6/6 e build canônica terminou com código 0.
- Runtime atravessou `sceKernelGetModuleInfoFromAddr` e parou em `_is_signal_return`, slot `0x628808`.
- Ainda sem primeiro frame.
