# Status — Meta 37

## Estado: Concluída (100%)

## Checklist
- [x] Integrar montagem `/savedata0` (`mount_savedata`, `umount_savedata`, `delete_savedata`) no `VfsDevice`.
- [x] Implementar stubs `sceSaveDataInitialize`, `sceSaveDataMount`, `sceSaveDataUmount` e `sceSaveDataDelete` em `orbis_hle`.
- [x] Registrar `libSceSaveData` no `NidResolver`.
- [x] Adicionar testes em `test_runtime_av.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
