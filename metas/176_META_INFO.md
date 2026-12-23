# Meta 176 — Identificar libc NID `DuW5ZqZv-70`

## Objetivo
Identificar e registrar explicitamente o NID libc `DuW5ZqZv-70` encontrado em PPSA21703, sem simular suporte a exceções guest que o runtime ainda não possui.

## Evidência
- PPSA21703 importa `DuW5ZqZv-70#j#j` pelo grupo libc.
- O catálogo público `zecoxao/sce_symbols` (`aerolib.csv`) associa o NID ao símbolo C++ mangled `_ZNKSt9exception6_RaiseEv` (`std::exception::_Raise() const`).
- A rotina solicita propagação/raise de exceção. O runtime atual não implementa propagação de exceções guest; o stub deve emitir diagnóstico explícito.

## Escopo
1. Registrar o NID no resolver para remover a ausência de símbolo.
2. Fazer o stub reportar o comportamento não suportado com erro explícito.
3. Validar regressão, build, `ctest`, cobertura PPSA21703 e build do C++ gerado.
