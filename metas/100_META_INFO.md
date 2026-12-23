# Meta 100 — Saltos Condicionais Próximos `0F 80`–`0F 8F` no Lifter

## Objetivo
Completar a família x86-64 de saltos condicionais próximos (`Jcc rel32`) `0F 80`–`0F 8F`, incluindo as condições de overflow, carry, paridade e sinal que ainda não são decodificadas.

## Escopo
1. Adicionar os `OpKind` que faltam para `jo`, `jno`, `jb`, `jae`, `jbe`, `ja`, `jp`, `jnp`, `js` e `jns`.
2. Emitir as condições usando flags do `CpuContext` e consumir o deslocamento rel32.
3. Testar decodificação/alvo e emissão, rodar `ctest` e medir cobertura PS5.
