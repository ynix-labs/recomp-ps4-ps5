# Meta 187 — `strncat` compartilhado PS4/PS5

## Objetivo
Implementar `strncat` no runtime guest e resolver o NID `kHg45qPC6f0` nos dois jogos Vampire Survivors.

## Evidência da medição inicial
- PS4: 169/830 NIDs, cobertura de instruções 614/627 (97,9266%); NID `kHg45qPC6f0#q#o` pendente.
- PS5: 176/664 NIDs, cobertura 420.290/435.231 (96,5671%); NID `kHg45qPC6f0#j#j` pendente.
- A tabela aerolib identifica `kHg45qPC6f0` como `strncat`.
- `ctest`: 5/5 aprovados.

## Critérios
- Acrescentar no máximo `n` caracteres, terminar o destino com NUL e retornar seu ponteiro.
- Resolver o NID nos perfis PS4 e PS5; testar limite n, fonte vazia e `n=0`.
- Rodar build, `ctest`, coverage e builds gerados nos dois jogos.

> Meta criada antes das alterações e do próximo push.

## Resultado
- O HLE acrescenta até `n` bytes, escreve NUL e retorna o destino; leituras são limitadas a 64 KiB e `n=0` não acessa a origem.
- NID `kHg45qPC6f0` resolvido para ambos os perfis. PS4: 170/830 NIDs (antes 169); PS5: 177/664 (antes 176).
- Instruções: PS4 614/627 (97,9266%); PS5 420.290/435.231 (96,5671%).
- Build principal, `ctest` 5/5 e builds gerados dos dois jogos passaram.
