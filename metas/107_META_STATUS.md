# Status — Meta 107

## Estado: Concluída (100%)

## Checklist
- [x] Decodificar opcode `0x3D` com e sem REX.W.
- [x] Emitir CMP acumulador/imediato sem escrever RAX e atualizar `CF`, `ZF`, `SF`, `OF` e `PF`.
- [x] Adicionar testes unitários para largura de operando e imediato.
- [x] Rodar `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: cobertura subiu de 94,5273% para 95,1132%; desconhecidas caíram de 20.529 para 18.366.
