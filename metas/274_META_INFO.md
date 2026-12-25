# Meta 274 — Import `operator new[]` do Limbo

## Objetivo
Resolver o NID libc `_Znam` (`hdm0YfMa7TQ#o#n`) usado pelo Limbo para alocação de arrays.

## Evidência
- Depois da correção REX.B da Meta 273, o runtime deixou de falhar na leitura inválida de `/libexec`.
- A execução avançou até `Unresolved import hdm0YfMa7TQ#o#n at 0x510BD8`.
- O NID corresponde a `_Znam` (`operator new[]`); o stub `scec_operator_new` já implementa a alocação de memória usada por `_Znwm`.

## Escopo
- Registrar o NID `_Znam` para o stub de alocação existente.
- Adicionar cobertura ao teste do NidResolver.
- Rodar CTest, regenerar e compilar o Limbo, então executar novamente.

## Critério de conclusão
O import é resolvido para o stub esperado, os testes passam e a execução avança além do ponto atual.

## Resultado
`hdm0YfMa7TQ#o#n` foi registrado para `scec_operator_new`, o teste de NidResolver passou, CTest ficou 6/6 e o Limbo recompilou. A execução eliminou o erro de `/libexec` e avançou até uma comparação envolvendo o literal `/ld-elf.so.1`; esse bloqueio segue na Meta 275.
