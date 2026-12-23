# Status — Meta 94

## Estado: Concluída (100%)

## Checklist
- [x] Decodificar `FF /6` em registrador e memória com SIB completo.
- [x] Emitir `push r/m64` e endereços indiretos de grupos 5 usando o endereço efetivo SIB.
- [x] Adicionar testes de `push rax` e `push [rax+rcx*4+8]`.
- [x] Rodar `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: cobertura `90,1842%`, com 37.965 instruções desconhecidas. O histograma ainda aponta `0xFF` e `0x01` como líderes; isso indica que os casos restantes de `0xFF` pedem análise por extensão ModRM.
