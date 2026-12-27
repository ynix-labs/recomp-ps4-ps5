# Status — Meta 347

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x2f4340` ao manifesto cumulativo.
- [x] Regenerar e compilar a build canônica única do Limbo (código 0).
- [x] Confirmar o destino `0x2f4340` na saída recompilada.
- [x] CTest passou 6/6.
- [x] Cobertura do ELF: 609.291/611.745 instruções (99,5989%); 145/547 NIDs resolvidos.
- [x] Executar e registrar a falha específica seguinte.
- [x] Atualizar documentação e criar a Meta 348 antes do envio ao GitHub.

## Evidência inicial
Com a seed `0x2f4340`, não há alvo indireto pendente no resumo. O bloqueio atual é uma leitura inválida em `guest_pc=0x318c5`, endereço `0xffffffffddddde3d`, dentro do caminho `sub_31880`; ainda sem janela ou primeiro frame.
