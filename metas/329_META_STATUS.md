# Status — Meta 329

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x18cf70` ao manifesto cumulativo.
- [x] Regenerar e compilar a build única canônica do Limbo (código 0).
- [x] CTest passou 6/6.
- [x] Executar: passou pela chamada em `0x30259` e identificou o próximo despacho em `0x1bafb8` → `0x1bafba`.
- [x] Registrar o bloco de destino na Meta 330 e atualizar a documentação.

## Evidência da execução
Execução medida em 26/12/2026: `0x18cf70` foi atravessado. Novo bloqueio: salto por registrador em `0x1bafb8` para `0x1bafba`; o bloco vem de uma jump table em `0x1bb19c` (entrada inicial `-0x1e2`). HLE=509, zero syscalls desconhecidas, sem primeiro frame.
