# Meta 15 — Status: Modo Dev no VFS (Sem Criptografia) & Threads Reais (`scePthreadCreate`)

> Info: [15_META_INFO](15_META_INFO.md) | Próxima Meta: [16_META_INFO](16_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `VfsDevice::mount_directory` implementado em [vfs_device.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/runtime/vfs_device.hpp) e [vfs_device.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/vfs_device.cpp) para leitura direta de `/app0` solto em disco durante desenvolvimento.
- [x] Criação e espera real de *threads* (`std::thread`) implementadas no [sync_manager.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/sync_manager.cpp), com stubs `scePthreadCreate`, `scePthreadJoin` e `scePthreadSelf` em [orbis_hle.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/orbis_hle.cpp) e NIDs registrados no [nid_resolver.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/loader/nid_resolver.cpp).
- [x] Separação de classes aplicada em `SpirvEmitter` ([spirv_emitter.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/runtime/spirv_emitter.hpp) / [spirv_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/spirv_emitter.cpp)) e reforçada no [AGENT.md](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/AGENT.md).
- [x] Testes validados em `vfs_pak_tests` e `runtime_av_tests` (**5/5 testes passando** no `ctest`).
