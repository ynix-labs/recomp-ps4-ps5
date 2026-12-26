# Status — Meta 327

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x18d060` ao manifesto cumulativo.
- [x] Regenerar e compilar a build única canônica do Limbo (código 0).
- [x] CTest passou 6/6.
- [x] Executar: passou pela chamada em `0x2FDE3` e parou em `Unresolved CallMemDisp at 0x18D070`, alvo `0x18d080`.
- [x] Registrar o próximo destino na Meta 328 e atualizar a documentação.

## Evidência da execução
Execução medida em 26/12/2026: `0x18d060` foi atravessado. Novo bloqueio: `Unresolved CallMemDisp at 0x18D070`, `this=0x1609e90`, vtable `0x5008a0`, destino `0x18d080`; HLE=509 e zero syscalls desconhecidas. Ainda sem primeiro frame.
