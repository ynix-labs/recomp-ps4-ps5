# Status — Meta 100

## Estado: Concluída (100%)

## Checklist
- [x] Decodificar todos os `Jcc rel32` `0F 80`–`0F 8F` como `JccRel` com condição e destino.
- [x] Emitir condições de overflow, carry, paridade, sinal, zero e comparação signed.
- [x] Testar os 16 códigos de condição e a emissão do salto.
- [x] Rodar `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: cobertura subiu de `91,2430%` para `91,8885%`; instruções desconhecidas caíram de `33.632` para `31.409`.
