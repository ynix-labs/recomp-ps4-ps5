# Status — Meta 105

## Estado: Concluída (100%)

## Checklist
- [x] Decodificar `48 83 /7` com ModRM RIP-relative e imm8 com sinal.
- [x] Emitir CMP sem alterar memória e atualizar `CF`, `ZF`, `SF`, `OF` e `PF`.
- [x] Adicionar teste unitário para alvo e código emitido.
- [x] Rodar `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: cobertura subiu de 93,5506% para 93,8284%; desconhecidas caíram de 24.525 para 23.383.
