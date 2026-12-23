# Meta 167 — Build C++ gerado para PPSA21703

## Objetivo
Fazer o projeto C++20 emitido para PPSA21703 compilar, corrigindo labels de branch ausentes e a leitura de operando 32-bit usada pelo código gerado.

## Escopo
1. Recuperar destinos de branch além do limite antigo e despachar alvos fora da função sem explodir o tamanho do projeto gerado.
2. Implementar `MemorySpace::read32`.
3. Cobrir o branch longo com teste e compilar o executável nativo de PPSA21703.
