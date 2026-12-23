# Status — Meta 102

## Estado: Concluída (100%)

## Checklist
- [x] Decodificar `REX.W + 0x63` como `MOVSXD r64, r/m32`, incluindo SIB e RIP-relative.
- [x] Emitir extensão de sinal de 32 para 64 bits sem alterar flags.
- [x] Testar formas de registrador, memória SIB, RIP-relative e código emitido.
- [x] Rodar `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: cobertura subiu de 91,8885% para 92,5425%; desconhecidas caíram de 31.409 para 28.701.
