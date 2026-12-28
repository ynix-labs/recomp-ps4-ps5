# Status — Meta 411

## Estado: Concluída (100%)

- [x] Medir runtime após a Meta 410 e confirmar que o destino indireto anterior está resolvido.
- [x] Identificar o NID pendente `uoUpLGNkygk` como `sceCommonDialogInitialize`.
- [x] Registrar o NID no perfil PS4 e implementar o HLE.
- [x] Adicionar testes do resolver e do handler.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Meta 410: build canônica código 0; CTest 6/6.
- Runtime após Meta 410: `alvos indiretos sem registro=0`; falha no import `uoUpLGNkygk#W#W` em `0x511170`; ainda sem submit GNM ou flip.
- Runtime após a correção: `sceCommonDialogInitialize`, `sceErrorDialogInitialize` e `sceNpCommerceDialogInitialize` foram chamados; o novo bloqueio é `Unresolved CallMemDisp` em `0x6D5C6`, destino `0x3D8B0`, `this=0x280E3B0`, vtable `0x4F0F80`. Ainda sem submit ou flip.
