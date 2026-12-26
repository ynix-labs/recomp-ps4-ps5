# Status — Meta 320

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x30720` ao manifesto cumulativo de seeds.
- [x] Regenerar e compilar a build única do Limbo (código 0).
- [x] CTest passou 6/6.
- [x] Executar o Limbo: passou por `0x2d0c7` e parou em `Unresolved CallMemDisp at 0x3074F`, alvo `0x197CB0`.
- [x] Registrar o novo gargalo na Meta 321 e atualizar a documentação.

## Evidência da execução
Execução medida em 26/12/2026: `0x30720` foi atravessado. Novo bloqueio: `Unresolved CallMemDisp at 0x3074F`, `this=0x15f6140`, vtable `0x501250`, destino `0x197cb0`; HLE=509 e zero syscalls desconhecidas. Ainda sem primeiro frame.
