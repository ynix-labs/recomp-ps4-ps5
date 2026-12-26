# Status — Meta 321

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x197cb0` ao manifesto cumulativo.
- [x] Regenerar e compilar a build única canônica do Limbo (código 0).
- [x] CTest passou 6/6.
- [x] Executar: o alvo `0x197cb0` foi atravessado; o próximo bloqueio é `Unresolved JmpMemDisp at 0x73077`, alvo `0x2c6c0`.
- [x] Registrar o próximo alvo na Meta 322 e atualizar a documentação.

## Evidência da execução
Execução medida em 26/12/2026: `0x197cb0` foi atravessado. Novo bloqueio: `Unresolved JmpMemDisp at 0x73077`, `this=0x2470`, vtable `0x4f00a0`, destino `0x2c6c0`; HLE=509 e zero syscalls desconhecidas. Ainda sem primeiro frame.
