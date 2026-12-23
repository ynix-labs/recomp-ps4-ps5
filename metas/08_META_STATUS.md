# Meta 08 — Status: Pipeline Unificado de Empacotamento Final (`.exe` + `data.pak`)

> Info: [08_META_INFO](08_META_INFO.md) | Próxima Meta: [09_META_INFO](09_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `CppEmitter` conectado ao `VfsDevice::mount_pak("data.pak", key)` com chave de 256 bits derivada da build e mascarada dentro do `.exe`.
- [x] Opções `--name <App>`, `--pack-assets <dir>` e `--build-exe` implementadas na CLI `ps4recomp`.
- [x] Suíte `e2e_pipeline_tests` ([test_e2e_pipeline.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/tests/test_e2e_pipeline.cpp)) gerando C++20, empacotando `data.pak` criptografado, compilando `.exe` nativo com CMake/MinGW e executando-o com sucesso (`5/5` testes passando no `ctest`).
