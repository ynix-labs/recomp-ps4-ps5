# Meta 20 — Status: Diagnóstico de Cobertura de Instruções & NIDs na CLI (`--coverage`)

> Info: [20_META_INFO](20_META_INFO.md) | Próxima Meta: [21_META_INFO](21_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Tipo [coverage_report.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/types/coverage_report.hpp) criado em `include/lifter/types/` documentado em PT-BR.
- [x] `X86Lifter::analyze_coverage` implementado em [x86_lifter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/lifter/x86_lifter.cpp) calculando percentual de decodificação x86-64 e NIDs resolvidos/ausentes.
- [x] Flag `--coverage` integrada na CLI [main.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/cli/main.cpp).
- [x] Teste de cobertura validado em `recomp_tests` (**5/5 testes passando** no `ctest`).
