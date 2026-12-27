# Status — Meta 335

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x3ebc0` ao manifesto cumulativo.
- [x] Regenerar e compilar a build única canônica do Limbo (código 0).
- [x] CTest passou 6/6.
- [x] Executar: passou pela chamada em `0x700F1` e parou em `Unresolved CallReg at 0x3EB59`, alvo `0x1b7920`.
- [x] Registrar o próximo destino na Meta 336 e atualizar a documentação.

## Evidência da execução
Execução medida em 26/12/2026: `0x3ebc0` foi atravessado. Novo bloqueio: `Unresolved CallReg at 0x3EB59`, destino `0x1b7920`; HLE=509 e zero syscalls desconhecidas. Ainda sem primeiro frame.
