# Status — Meta 344

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x1b93f0` ao manifesto cumulativo.
- [x] Regenerar e compilar a build canônica única do Limbo (código 0).
- [x] Confirmar a função `sub_1b93f0` na saída recompilada.
- [x] CTest passou 6/6.
- [x] Cobertura do ELF: 609.291/611.745 instruções (99,5989%); 145/547 NIDs resolvidos.
- [x] Executar e observar o runtime avançar para outro caminho.
- [x] Atualizar documentação e criar a Meta 345 antes do envio ao GitHub.

## Evidência inicial
O destino `0x1b93f0` está presente na build e foi atravessado. Na execução mais recente, o runtime parou em outro caminho, em `Unresolved CallMemDisp at 0x6A6C5`, com `this=0x4F40`, vtable `0x4F34C0` e destino `0x6FD20`; HLE=509 e syscalls desconhecidas=0. Ainda sem janela ou primeiro frame.
