# Status — Meta 367

## Estado: Concluída (100%)

## Checklist

- [x] Registrar o NID `crb5j7mkk1c` como `_is_signal_return` no perfil PS4.
- [x] Implementar retorno zero enquanto não há trampoline de sinal guest.
- [x] Adicionar teste do NID e do valor de retorno; CTest passou 6/6.
- [x] Executar a build canônica do Limbo (código 0) e medir o runtime.
- [x] Registrar o próximo import e abrir a Meta 368 antes da publicação.

## Medição inicial

- Meta 366: CTest passou 6/6 e build canônica terminou com código 0.
- Runtime atravessou `sceKernelGetModuleInfoFromAddr` e parou em `_is_signal_return`, slot `0x628808`.
- Runtime atravessou `_is_signal_return` e parou em `tZY4+SZNFhA#A#B` (`msync`), slot `0x6287F8`.
- Ainda sem primeiro frame.
