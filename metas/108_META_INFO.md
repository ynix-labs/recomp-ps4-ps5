# Meta 108 — Resolver NIDs Importados do PS5 com Mapa Público Verificado

## Objetivo
Ampliar a resolução de imports reais de `PPSA21703/eboot.bin`, hoje em 14/664, usando nomes candidatos de um mapa público de NIDs e validando cada associação antes de incorporá-la ao resolver.

## Escopo
1. Cruzar os imports desconhecidos do binário com um mapa público e rastreável.
2. Registrar somente associações validadas e com módulo/contexto compatível.
3. Adicionar testes de resolução e medir novamente o total de NIDs PS5 resolvidos.

## Fonte de candidatos
`[zecoxao/sce_symbols aerolib.csv @ 6fd62a1](https://github.com/zecoxao/sce_symbols/tree/6fd62a1ecd9574ee3394343fff84e3b4568217c1)`. O snapshot é usado como índice de candidatos; somente NIDs com implementação HLE local foram registrados.
