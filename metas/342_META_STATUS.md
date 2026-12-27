# Status — Meta 342

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x197b80` ao manifesto cumulativo.
- [x] Regenerar e compilar a build única canônica do Limbo (código 0).
- [x] CTest da raiz passou 6/6.
- [x] Cobertura do ELF: 609.291/611.745 instruções (99,5989%); 145/547 NIDs resolvidos.
- [x] Executar e registrar o próximo bloqueio.
- [x] Atualizar documentação e criar a Meta 343 antes do envio ao GitHub.

## Evidência da execução
O runtime passou pelo alvo `0x197b80`. A execução imprimiu `shaderBinarySize 624 is not equal to Program size 544` e parou em `Unresolved CallMemDisp at 0x19387E`, destino guest `0x1B9810`; HLE=509, syscalls desconhecidas=0. Sem janela ou primeiro frame. A mensagem de tamanho foi registrada como diagnóstico; ainda não há evidência de que seja a causa da parada.
