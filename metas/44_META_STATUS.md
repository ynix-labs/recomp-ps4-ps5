# Status — Meta 44

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar suporte a janela nativa Win32 (`enable_window_mode`, `close_window`, `pump_events`, `window_active`, `should_close`) no `VideoOutDevice` (`gpu_backend.hpp` / `gpu_backend.cpp`), mantendo modo *headless* para testes.
- [x] Integrar `pump_events()` em `VideoOutDevice::submit_flip`.
- [x] Adicionar testes em `tests/test_runtime_av.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
