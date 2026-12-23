# Meta 41 — Extração e Análise do `Limbo.pkg` (`games/examples/sem_divisao/Limbo`)

## Objetivo
Usar o `ps4recomp` para extrair e inspecionar o `games/examples/sem_divisao/Limbo/Limbo.pkg`, validando o parser de `.pkg`/PFS/`param.sfo`, identificando o `eboot.bin` (SELF) e módulos `.prx`/`.sprx`, e gerando o relatório de cobertura do `X86Lifter` e `NidResolver` para orientar os próximos passos de execução nativa do Limbo sem divisão.

## Escopo Técnico
1. **Extração via CLI (`ps4recomp`):**
   - Extrair `games/examples/sem_divisao/Limbo/Limbo.pkg` para `games/examples/sem_divisao/Limbo/extracted/`.
2. **Inspeção de `param.sfo` e `eboot.bin`:**
   - Verificar `TITLE_ID` (`CUSA01664`), `eboot.bin`, segmentos SELF, tabela de símbolos/NIDs importados e taxa de cobertura do `X86Lifter`.
3. **Ajustes se necessários:**
   - Corrigir eventuais lacunas encontradas no parser PKG/SELF ou registrar NIDs faltantes identificados na análise real do `eboot.bin`.
4. **Testes:**
   - Manter 100% dos testes (`5/5` suítes) passando via `ctest`.

## Critério de Conclusão
- `Limbo.pkg` extraído/inspecionado com sucesso em `games/examples/sem_divisao/Limbo/extracted/`, cobertura documentada e `ctest` passando 100%.
