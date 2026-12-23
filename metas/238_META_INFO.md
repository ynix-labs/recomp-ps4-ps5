# Meta 238 — Chamadas internas e exports IL2CPP

## Objetivo
Priorizar chamadas internas alcançáveis no PS5 e identificar os exports IL2CPP do PS4 com resolução por módulo.

## Evidência
O PS5 omitiu a chamada 0x7C1F40. O PS4 aguarda il2cpp_api_register_symbols no módulo Il2CppUserAssemblies.

## Critérios
Eliminar a omissão silenciosa de chamadas, testar a descoberta e verificar o export no PRX real.
