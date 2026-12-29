# Status — Meta 478

## Estado: Concluída (100%)

- [x] Identificar `eXbUSpEaTsA` como `scePthreadAttrSetinheritsched`.
- [x] Validar `inheritsched` como `0/1` e armazenar no atributo de thread.
- [x] Testar resolver/handler; CTest passou 6/6.
- [x] Build canônica terminou com `limbo: 0`; runtime avançou ao próximo NID.
- [x] Atualizar docs e abrir Meta 479 antes da publicação.

## Resultado medido

- Novo import: `3qxgM4ezETA#n#l` (`scePthreadAttrSetaffinity`) em `0x510FE8`.
- Sintoma paralelo: thread `0x2F82D` lança `std::out_of_range` ao chamar `scec_length_error`; pendente de investigação.
