# Status — Meta 296

## Estado: Concluída (100%)

## Checklist
- [x] Identificar `IOnSvHzqu6A` como `sceKernelSetEventFlag`.
- [x] Registrar o destino indireto pendente `0x1BA500`.
- [x] Implementar set de bits do event flag.
- [x] Adicionar teste direcionado de alteração de estado e handle inválido.
- [x] CTest: 6/6 suítes aprovadas.
- [x] Regenerar e executar o Limbo; o import `sceKernelSetEventFlag` foi resolvido.
- [x] Registrar o próximo bloqueio: leitura inválida em `guest_pc=0x1a968c`, com alvos indiretos `0x1ba500` e `0x1b7a80` ainda sem registro.
- [x] Atualizar a documentação e abrir a Meta 297.
