# Status — Meta 368

## Estado: Concluída (100%)

## Checklist

- [x] Registrar `tZY4+SZNFhA` como `msync` no perfil PS4.
- [x] Implementar validação de flags, intervalo mapeado e arredondamento de páginas.
- [x] Adicionar testes de sucesso e falhas.
- [x] CTest passou 6/6, build canônica terminou com código 0 e runtime passou pelo import.
- [x] Atualizar documentação e abrir a Meta 369 antes da publicação.

## Medição inicial

- Meta 367: CTest passou 6/6 e build canônica terminou com código 0.
- Runtime passou por `_is_signal_return` e parou em `msync` no slot `0x6287F8`.
- Args observados: endereço `0x5C7000`, comprimento `4096`, flags `MS_ASYNC`.
- Runtime passou por `msync` e parou em `CallMemDisp` na origem `0x58CA7E`, alvo guest `0x5857E0` (Meta 369).
- Ainda sem primeiro frame.
