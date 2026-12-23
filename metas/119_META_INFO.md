# Meta 119 — HLE `strtol`

## Objetivo
Implementar e resolver `strtol` (`mXlxhmLNMPg`), conversão de string para inteiro com base configurável no runtime C do ELF PS5.

## Escopo
1. Suportar espaços, sinal, base 0/autodetecção, bases 2–36 e ponteiro final opcional.
2. Mapear o NID e testar conversões, ausência de dígitos e ponteiro final.
3. Fazer build completo, rodar `ctest` e medir NIDs no PS5.
