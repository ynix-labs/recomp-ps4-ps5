# Status — Meta 184

## Estado: Concluída (100%)

### PS4 — CUSA47783
- [x] Implementar trylock não bloqueante no `SyncManager`/HLE.
- [x] Registrar NID `K-jXhbt2gn4`; testar sucesso, ocupado e handle inválido.
- [x] Coverage: 97,9266%; 167/830 NIDs; build nativo gerado concluído.

### PS5 — PPSA21703
- [x] Registrar NID D2 de `std::runtime_error` com destrutor guest.
- [x] Testar limpeza da string guest; coverage 96,5671%, 174/664 NIDs; build gerado concluído.

### Verificação comum
- [x] Build principal e `ctest` 5/5.
- [x] Coverage e builds gerados de PS4 e PS5.
- [x] Uma lacuna corrigida e medida em cada plataforma.
