# Meta 184 — Trylock POSIX PS4 e destrutor runtime_error PS5

## Objetivo por plataforma

- **PS4 CUSA47783:** resolver o NID pendente `K-jXhbt2gn4` (`pthread_mutex_trylock`) com semântica não bloqueante e código `EBUSY` quando ocupado.
- **PS5 PPSA21703:** resolver `oe9tS0VztYk` (`_ZNSt13runtime_errorD2Ev`) usando a limpeza de `std::string` guest já inspecionada no módulo do jogo.

## Evidência da medição inicial
- PS4: 614/627 instruções (97,9266%), 165/830 NIDs; o NID `K-jXhbt2gn4` aparece como ausente e o catálogo aerolib o identifica como `pthread_mutex_trylock`.
- PS5: 420.290/435.231 instruções (96,5671%), 173/664 NIDs; o NID `oe9tS0VztYk` aparece como ausente e o catálogo identifica `_ZNSt13runtime_errorD2Ev`.
- `ctest`: 5/5 passaram antes da implementação.

## Critérios
- Trylock retorna sucesso quando adquire a mutex, `EBUSY` se já estiver bloqueada e erro para handle inválido.
- O destrutor runtime_error usa layout guest confirmado, libera apenas memória gerenciada pelo heap guest e normaliza a string.
- Testes, coverage de ambos os jogos e builds nativos PS4/PS5 passam.

> Meta criada antes das alterações e do próximo push.

## Resultado
- **PS4:** `pthread_mutex_trylock` implementado com retorno `0`, `EBUSY` (`16`) ou erro de handle; 167/830 NIDs resolvidos (antes: 165). Cobertura: 614/627 (97,9266%).
- **PS5:** `std::runtime_error::~runtime_error()` D2 mapeado à limpeza guest já verificada; 174/664 NIDs resolvidos (antes: 173). Cobertura: 420.290/435.231 (96,5671%).
- Build principal, `ctest` (5/5) e executáveis gerados dos dois jogos concluídos.
- Logs de cobertura e compilação guardados nas pastas correspondentes sob `work/` (ignoradas pelo Git).
