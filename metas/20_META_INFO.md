# Meta 20 — Info: Diagnóstico de Cobertura de Instruções & NIDs na CLI (`--coverage`)

> Índice: [Metas](README.md) | Status: [20_META_STATUS](20_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Adicionar um modo de diagnóstico `--coverage` na CLI `ps4recomp` para analisar qualquer `eboot.bin` / `ELF64` de PS4 e gerar um relatório claro mostrando:
- Percentual de instruções x86-64 decodificadas vs. desconhecidas (`OpKind::Unknown`).
- Quantos NIDs importados já possuem stub no `NidResolver` vs. quantos ainda precisam ser implementados.

## Escopo Planejado
- Tipo `CoverageReport` em `include/lifter/types/coverage_report.hpp`.
- Analisador de cobertura no `X86Lifter` + flag `--coverage` na CLI `ps4recomp`.
- Testes automatizados no `recomp_tests` validando cálculo de cobertura de instruções e NIDs.
