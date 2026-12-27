# Status — Meta 330

## Estado: Concluída (100%)

## Checklist
- [x] Registrar os seis destinos da jump table no manifesto: `0x1bafba`, `0x1bafe6`, `0x1bb012`, `0x1bb02b`, `0x1bb040`, `0x1bb072`.
- [x] Regenerar e compilar a build única canônica do Limbo (código 0).
- [x] CTest passou 6/6.
- [x] Executar: passou pela tabela em `0x1bafb8` e parou em `Unresolved JmpReg at 0x1BB63E`, alvo `0x1bb678`.
- [x] Registrar o novo bloqueio na Meta 331 e atualizar a documentação.

## Evidência da execução
Execução medida em 26/12/2026: os seis destinos foram semeados e o runtime passou por `0x1bafb8`. O novo bloqueio é `Unresolved JmpReg at 0x1BB63E`, destino `0x1bb678`; HLE=509 e zero syscalls desconhecidas. Ainda sem primeiro frame.
