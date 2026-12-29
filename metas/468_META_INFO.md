# Meta 468 — Resolver `sceGnmSetCsShader` importado pelo Limbo

## Objetivo

Resolver explicitamente o NID `KXltnCwEJHQ` de `sceGnmSetCsShader` no perfil Orbis PS4 e fazer o runtime avançar da importação em `0x511960` com diagnóstico dos argumentos recebidos.

## Medição

- Após a Meta 467, o runtime não tem alvos indiretos pendentes e para em `Unresolved import KXltnCwEJHQ#f#f at 0x511960`.
- A consulta de imports do SELF aponta `KXltnCwEJHQ#f#f` como único NID ausente; a base consultada identifica `KXltnCwEJHQ` como `sceGnmSetCsShader`.
- Argumentos registrados no runtime: `rdi=3046460`, `rsi=25`, `rdx=3045844`, `rcx=0`, `r8=3045876`, `r9=64`.

## Critérios

- Adicionar o NID e nome da biblioteca/função ao perfil Orbis PS4.
- Implementar um handler explícito que registre os argumentos e sinalize payloads ainda não suportados sem fingir submissão gráfica.
- Adicionar teste do resolver e do handler; CTest 6/6.
- Compilar o build canônico e executar o Limbo para medir o próximo bloqueio. Atualizar docs e publicar antes da próxima meta.
