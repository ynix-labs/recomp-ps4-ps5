# Meta 210 — Verificação rápida de função

## Objetivo
Adicionar uma verificação de decodificação de função diretamente no ELF, sem gerar ou compilar o jogo inteiro.

## Evidência
Cada recompilação PS5 demora vários minutos. A inicialização ainda falha em uma função com instruções não traduzidas.

## Critérios
Percorrer os blocos alcançáveis de uma função com limite explícito, informar a primeira instrução desconhecida e testar o resultado.
