# Status — Meta 371

## Estado: Concluída (100%)

## Checklist

- [x] Identificar `zE-wXIZjLoM` como `sceKernelDebugRaiseExceptionOnReleaseMode` de `libkernel`.
- [x] Registrar o import e implementar log do código com retorno de sucesso; adicionar testes.
- [x] CTest passou 6/6 e build canônica terminou com código 0.
- [x] Runtime passou pelo import e revelou o próximo destino indireto.
- [x] Atualizar documentação e abrir a Meta 372 antes da publicação.

## Medição inicial

- Meta 370: CTest passou 6/6; build canônica terminou com código 0.
- Runtime passou pelo alvo `0x5BEAD0` e parou em `zE-wXIZjLoM#A#B`, slot `0x628650`.
- HLE registrou o código `0xA0020008`; runtime passou pelo import e parou em `CallReg` na origem `0x5BD571`, destino guest `0x5BE6A0`.
- Ainda sem primeiro frame.
