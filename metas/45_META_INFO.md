# Meta 45 — Backend de Áudio Nativo (`AudioOutDevice` + PCM/WinMM) no `orbis_runtime`

## Objetivo
Implementar a classe `AudioOutDevice` (`include/runtime/audio_backend.hpp` / `src/runtime/audio_backend.cpp`) para gerenciar portas de áudio Orbis OS (`sceAudioOutOpen`, `sceAudioOutOutput`, `sceAudioOutClose`), contabilizar amostras/buffers enviados, controlar taxa de amostragem/canais e oferecer saída PCM opcional via WinMM (`winmm`) fora do modo *headless*.

## Escopo Técnico
1. **Classe `AudioOutDevice` (`include/runtime/audio_backend.hpp` / `src/runtime/audio_backend.cpp`):**
   - Gerenciar handles de portas (`open(user_id, type, index, len, freq, param)`), `output(handle, ptr, mem)` e `close(handle)`, além de `AudioOutStats` em `include/runtime/types/audio_out_stats.hpp`.
2. **Integração em `orbis_hle` (`src/runtime/orbis_hle.cpp`) e `CMakeLists.txt` / `CppEmitter`:**
   - Conectar `sceAudioOutOpen`, `sceAudioOutOutput` e `sceAudioOutClose` ao `AudioOutDevice`.
3. **Testes (`tests/test_runtime_av.cpp`):**
   - Testar abertura, envio de buffer PCM em `MemorySpace`, estatísticas de amostras e fechamento de porta.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
