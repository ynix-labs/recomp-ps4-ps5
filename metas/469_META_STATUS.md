# Status — Meta 469

## Estado: Concluída (100%)

- [x] Capturar o crash em `0x21CA80` após a Meta 468.
- [x] Confirmar bytes `49 85 8C 34 C8 03 00 00` no preflight de `0x21CA79`.
- [x] Implementar `TEST r/m64, r64` incluindo SIB, REX.B e disp32.
- [x] Adicionar regressão dos bytes reais; CTest passou 6/6.
- [x] Build canônica passou; preflight decodifica 22 instruções a partir de `0x21CA79`.
- [x] Runtime passou além de `0x21CA80` e avançou até outra importação.
- [x] Atualizar documentação e criar a Meta 470 antes da publicação.

## Resultado medido

- O crash em `0x21CA80` desapareceu no executável atualizado.
- O runtime chamou `sceGnmSetCsShader` e parou em `Unresolved import jg33rEKLfVs#f#f at 0x511A88`, HLE=518, alvos indiretos sem registro=0.
- O NID `jg33rEKLfVs` foi identificado como `sceGnmIsUserPaEnabled` de `libSceGnmDriver`.
