# Status — Meta 93

## Estado: Concluída (100%)

## Checklist
- [x] Decodificar `0F 1F /0`, consumindo ModRM, SIB, deslocamentos e endereço relativo a RIP.
- [x] Reutilizar a emissão `Nop`, sem efeitos colaterais.
- [x] Testar formas ModRM de registrador, SIB com deslocamento e RIP-relative.
- [x] Rodar `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: cobertura subiu de `89,1313%` para `90,1832%`; instruções desconhecidas caíram de `42.736` para `37.969`.
