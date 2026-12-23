# Status — Meta 45

## Estado: Pendente

## Checklist
- [ ] Criar `AudioOutStats` e `AudioOutDevice` (`audio_backend.hpp` / `audio_backend.cpp`).
- [ ] Conectar `sceAudioOutOpen`, `sceAudioOutOutput` e `sceAudioOutClose` ao `AudioOutDevice`.
- [ ] Incluir `audio_backend.cpp` no `CMakeLists.txt` e no `CppEmitter`.
- [ ] Adicionar testes em `test_runtime_av.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
