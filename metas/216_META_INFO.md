# Meta 216 — Ferramentas de diagnóstico rápido

## Objetivo
Adicionar ferramentas Python para triagem, comparação e validação antes da compilação integral.

## Evidência
O build PS5 demora vários minutos. O preflight já localiza instruções pendentes no ELF em cerca de um segundo.

## Critérios
Expor um relatório JSON do decoder e dos imports, criar scripts de consulta e comparação, testar o gatekeeper e documentar limites e dependências.
