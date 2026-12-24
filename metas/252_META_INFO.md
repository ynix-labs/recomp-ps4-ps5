# Meta 252 — LOOP no PS4 e no PRX PS5

- PS4: implementar `LOOP`, `LOOPE` e `LOOPNE` rel8, cobrindo as lacunas do ELF principal.
- PS5: implementar as mesmas instruções para o PRX IL2CPP, onde o scanner encontrou 468 ocorrências de `LOOP`.
- Validar os dois alvos com CTest, gate, builds seriais e execução limitada.
