# Status — Meta 346

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x3ea90` ao manifesto cumulativo.
- [x] Regenerar e compilar a build canônica única do Limbo (código 0).
- [x] Confirmar a função `sub_3ea90` na saída recompilada.
- [x] CTest passou 6/6.
- [x] Cobertura do ELF: 609.291/611.745 instruções (99,5989%); 145/547 NIDs resolvidos.
- [x] Executar e registrar o bloqueio observável atual.
- [x] Atualizar documentação e criar a Meta 347 antes do envio ao GitHub.

## Evidência inicial
`0x3ea90` está presente na saída recompilada. Na execução mais recente, o runtime parou em outro caminho concorrente, em `Unresolved CallMemDisp at 0x6A72C`, destino guest `0x2F4340`, com `this=0x4F40` e vtable `0x4F34C0`; HLE=509 e syscalls desconhecidas=0. Não afirmamos uma ordem linear entre threads. Ainda sem janela ou primeiro frame.
