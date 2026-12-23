# Meta 178 — Investigar destrutor guest `std::ios_base::failure`

## Objetivo
Determinar uma implementação fiel para o NID `N2f485TmJms` (`_ZNSt8ios_base7failureD1Ev`) usando o layout e a cadeia de destruição C++ guest da versão de libc de PPSA21703; não contar um no-op como suporte.

## Medição inicial
- PPSA21703 após Meta 177: 131/664 NIDs resolvidos; 533 pendentes.
- Primeiro NID pendente: `N2f485TmJms#j#j`.
- Catálogo `zecoxao/sce_symbols`: `_ZNSt8ios_base7failureD1Ev`.
- O alvo tem outros símbolos C++ relacionados (`std::runtime_error`, `std::system_error`); layout/string e ownership precisam ser confirmados antes de implementar.

## Escopo
1. Verificar código-fonte/ABI de libc PS5 relevante e descobrir se o ELF do jogo ou seus módulos fornecem layout/implementação utilizável.
2. Implementar destruição equivalente em memória guest e teste quando houver evidência suficiente.
3. Se a evidência for insuficiente, manter o NID pendente e registrar precisamente o dado necessário para uma implementação correta.
