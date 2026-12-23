# Meta 176 — Identificar libc NID `DuW5ZqZv-70`

## Objetivo
Identificar o nome e a assinatura do próximo NID libc pendente `DuW5ZqZv-70` em PPSA21703 e só então adicionar sua resolução HLE compatível.

## Medição inicial
- Grupo `libc/libc.prx`: 96 imports pendentes após Meta 175.
- `DuW5ZqZv-70#j#j` é o primeiro NID pendente desse grupo.

## Escopo
1. Procurar o NID em fontes/catálogos verificáveis e confirmar o nome.
2. Implementar uma HLE pequena se a semântica e ABI forem confirmáveis; caso contrário, registrar o resultado da pesquisa sem inventar stub.
3. Testar resolução e build, rodar `ctest` e medir PPSA21703.
