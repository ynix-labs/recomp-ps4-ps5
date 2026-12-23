# Meta 237 — Metadados SELF e consulta de memória direta

## Objetivo
Ler os exports reais dos módulos SELF usados pelo PS4 e atender sceKernelDirectMemoryQuery no PS5.

## Evidência
O PS4 parou em il2cpp_api_register_symbols, export do módulo Il2CppUserAssemblies. O PS5 parou em sceKernelDirectMemoryQuery.

## Critérios
Validar a leitura de metadados SELF com testes sintéticos e o módulo local. Implementar a consulta de alocações diretas e corrigir o canário PS5 via GLOB_DAT, identificado no teste real.
