# Status — Meta 182

## Estado: Concluída

### PS4 — CUSA47783
- [x] Associar os NIDs POSIX mutex/thread a HLEs Orbis existentes compatíveis.
- [x] Testar mutex guest: init, lock, unlock e destroy.
- [x] Coverage: 97,8328%; 163/830 NIDs.
- [x] Build nativo gerado concluído.

### PS5 — PPSA21703
- [x] Implementar o NID `V23qt24VPVs` com objeto guest estável e dispatch virtual mínimo.
- [x] Testar repetição do getter, `name()` e `message()` pelo dispatch.
- [x] Coverage: 96,1902%; 171/664 NIDs.
- [x] Build nativo gerado concluído.

### Verificação comum
- [x] Build principal.
- [x] `ctest`: 5/5.
- [x] Uma lacuna corrigida e medida em cada plataforma.
