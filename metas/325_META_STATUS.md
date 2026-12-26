# Status — Meta 325

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x2c6d0` ao manifesto cumulativo.
- [x] Regenerar e compilar a build única canônica do Limbo (código 0).
- [x] CTest passou 6/6.
- [x] Executar: o fluxo avançou após `0x2c7c0` e parou no próximo salto, `Unresolved JmpMemDisp at 0x2FB67`, alvo `0x18d010`.
- [x] Registrar o próximo destino na Meta 326 e atualizar a documentação.

## Evidência da execução
Execução medida em 26/12/2026: `0x2c6d0` foi atravessado. Novo bloqueio: `Unresolved JmpMemDisp at 0x2FB67`, `this=0x1609e90`, vtable `0x5008a0`, destino `0x18d010`; HLE=509 e zero syscalls desconhecidas. Ainda sem primeiro frame.
