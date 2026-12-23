# Status — Meta 103

## Estado: Concluída (100%)

## Checklist
- [x] Decodificar `REX.W + 0x39` para registrador, memória/SIB e RIP-relative.
- [x] Emitir comparação sem escrita no destino e calcular `CF`, `ZF`, `SF`, `OF` e `PF`.
- [x] Adicionar testes unitários para registrador, SIB e emissão.
- [x] Rodar `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: cobertura subiu de 92,5425% para 93,5506%; desconhecidas caíram de 28.701 para 24.525.
