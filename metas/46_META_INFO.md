# Meta 46 — Entrada de Controle Nativa (`PadDevice` + Teclado Win32 -> `ScePadData`)

## Objetivo
Implementar a classe `PadDevice` (`include/runtime/pad_backend.hpp` / `src/runtime/pad_backend.cpp`) para mapear o estado de controle do DualShock 4 (`ScePadData`: botões digitais, analógicos `lx/ly/rx/ry` e gatilhos `l2/r2`) e ler teclas do teclado no Windows (`GetAsyncKeyState` quando habilitado) para alimentar `scePadReadState`.

## Escopo Técnico
1. **Struct `PadState` (`include/runtime/types/pad_state.hpp`) e Classe `PadDevice` (`include/runtime/pad_backend.hpp` / `src/runtime/pad_backend.cpp`):**
   - `open(user_id, type, index)`, `close(handle)`, `set_virtual_state(buttons, lx, ly, rx, ry)`, `read_state(handle, MemorySpace&, pad_data_ptr)` (com suporte a captura de teclado Win32 opcional via `enable_keyboard_input(bool)`).
2. **Integração em `orbis_hle` (`src/runtime/orbis_hle.cpp`), `CMakeLists.txt` e `CppEmitter`:**
   - Conectar `scePadInit`, `scePadOpen` e `scePadReadState` ao `PadDevice`.
3. **Testes (`tests/test_runtime_av.cpp`):**
   - Validar abertura, injeção de estado virtual e leitura da estrutura `ScePadData` em `MemorySpace`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
