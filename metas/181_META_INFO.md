# Meta 181 — Alcançar paridade PS4 com PPSA21703

## Objetivo
Elevar CUSA47783 ao patamar já medido em PPSA21703 antes de retomar trabalho em paralelo nos dois alvos.

## Baseline comparável após Meta 180
- PS5 PPSA21703: 95,4509% das instruções, 132/664 NIDs resolvidos (Meta 172/178).
- PS4 CUSA47783: 93,9914% das instruções (657/699), 117/830 NIDs resolvidos; contexto parseado em 830/830.
- Build nativo gerado do PS4 concluiu após corrigir os identificadores de função derivados de símbolos ELF.
- Testes do repositório: 5/5 passaram.

## Escopo
1. Resolver NIDs PS4 ativos e corrigir associação de módulo/biblioteca quando os metadados do ELF permitirem.
2. Reduzir os 42 opcodes desconhecidos o suficiente para superar a cobertura PS5 atual de 95,4509%.
3. Revalidar cobertura, suíte completa e build do executável PS4 gerado; só então retomar Meta 179/PS5 em paralelo.

## Limitação atual
O `eboot.bin` analisado foi extraído e teve o SELF descriptografado com ferramentas de referência locais. Esse fluxo ainda não está integrado ao `ps4recomp`; o PKG original continua sem extração PFS direta com a passcode padrão.

> Gerado na Meta 180 do Ynix Recomp PS4 & PS5.
