# Meta 191 — HLE `__udivti3` PS4/PS5

## Objetivo
Implementar divisão unsigned de 128 bits usada pelo runtime compilado e resolver o NID `802pFCwC9w0` nos imports do Vampire Survivors PS4 e PS5.

## Evidência inicial
- PS4: 174/830 NIDs resolvidos; `802pFCwC9w0#q#o` está pendente.
- PS5: 181/664 NIDs resolvidos; `802pFCwC9w0#j#j` está pendente.
- `aerolib.csv` identifica o NID como `__udivti3`.
- Projetos gerados existentes: `generated_meta190` em cada plataforma. Reutilizar essas pastas para evitar novas cópias.

## Critérios
- Implementar divisão de inteiros de 128 bits sem depender de `__int128` nativo.
- Cobrir quocientes, resto irrelevante, operandos altos e divisor zero nos testes.
- Validar teste, coverage e build para PS4 e PS5 reaproveitando as pastas existentes.

> Meta criada antes das alterações e do próximo push.

## Resultado
- HLE `__udivti3` implementada com divisão binária de 128 bits e retorno no par RDX:RAX.
- NID `802pFCwC9w0` resolvido em PS4 e PS5: PS4 175/830; PS5 182/664.
- Coverage de instruções permaneceu em PS4 614/627 (97,9266%) e PS5 420.290/435.231 (96,5671%).
- Testes principais: `ctest` 5/5 aprovados. Builds gerados PS4/PS5 concluídos em `work/PS4/.../build` e `work/PS5/.../build`.
