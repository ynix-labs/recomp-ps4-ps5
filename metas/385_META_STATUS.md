# Status — Meta 385

## Estado: Concluída (100%)

- [x] Confirmar janela ativa e zero submissões gráficas.
- [x] Confirmar saída normal do processo guest com RAX=0.
- [x] Localizar workers criados em `0x195820` sem função registrada e que, por isso, retornavam sem executar o guest.
- [x] Adicionar `0x195820` e `0x2F390` ao manifesto persistente de seeds e confirmar que as funções são geradas e registradas.
- [x] Validar CTest (6/6), compilar a build canônica e rodar o Limbo após a mudança.
- [x] Registrar a chamada indireta inválida em `0x195A54` como próximo bloqueio na Meta 386.

## Resultado

- Antes: `window=1 submits=0 packets=0 draws=0 flips=0`; RAX=0; `guest_pc` final `0x38AF4B`.
- Após registrar os workers: seis threads iniciam em `0x195820` com `registered=1`; o processo chega a `Unresolved CallMemDisp at 0x195A54` e termina com erro nativo. O endereço `0x2F390` também foi gerado e registrado.
- CTest: 6/6 passou. Build canônica concluída em `games/build/standalone/Limbo/build/Limbo.exe`.
- Primeiro frame: não confirmado.
