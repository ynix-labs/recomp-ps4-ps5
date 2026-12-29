# Meta 470 — Resolver `sceGnmIsUserPaEnabled` do Limbo

## Objetivo

Registrar o NID `jg33rEKLfVs` como `sceGnmIsUserPaEnabled` no perfil Orbis PS4 e fornecer a resposta HLE desativada (`false`) usada pelo runtime de PC.

## Medição

- A Meta 469 corrigiu `TEST r/m64, r64` em `0x21CA79`; preflight decodifica até `0x21CAAF`, CTest passou 6/6 e o runtime ultrapassou o crash em `0x21CA80`.
- O runtime agora falha em `Unresolved import jg33rEKLfVs#f#f at 0x511A88`.
- A tabela de imports identifica `jg33rEKLfVs` como `sceGnmIsUserPaEnabled`, stub booleano do libSceGnmDriver.

## Critérios

- Registrar NID, biblioteca e símbolo no perfil Orbis PS4.
- Implementar handler booleano explícito que retorne false e registre a chamada.
- Testar resolver e handler; CTest 6/6.
- Gerar/buildar o Limbo e confirmar avanço no runtime; atualizar docs e publicar antes da próxima meta.
