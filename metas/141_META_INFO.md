# Meta 141 — HLE stdio `fflush`

## Objetivo
Implementar e resolver `fflush` (`MUjC4lbHrK4`) para handles stdio do VFS, cujas gravações são persistidas imediatamente.

## Escopo
1. Validar handle individual e aceitar ponteiro nulo para flush global sem buffer pendente.
2. Mapear NID e testar handle válido/inválido e nulo.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
