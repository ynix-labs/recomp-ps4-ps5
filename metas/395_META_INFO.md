# Meta 395 — Mapear os campos que excedem o payload de shader

## Objetivo

Identificar quais campos do registro 1352 de `limbo_boot.pkgps4` levam `sub_219BE0` a calcular 8.720 bytes e confirmar se esses valores são offsets, contagens ou referências a dados externos.

## Evidências iniciais

- O registro 1352 corresponde a `derived/ps4/data/shaders/fixedfunction.fxFixedFunction2DUVVS.d`, tem hash `0x479D7518`, offset lógico `0x12472CE` e tamanho `0x270` (624 bytes).
- A execução atual reproduz `shaderBinarySize 624` contra `Program size 8720` em `guest_pc=0x219D90`.
- O cabeçalho contém `0xEC` no deslocamento `+0x10`. O parser usa esse valor como deslocamento para ler campos e constrói ponteiros que acabam em `+0xDC8`, `+0x19D8` e `+0x2178`.
- A saída observada contém referências além do final do payload; ainda não foi estabelecido se o formato usa dados externos ou se a estrutura foi interpretada incorretamente.
- `ctest --test-dir build --output-on-failure` passou 6/6. A cobertura atual reportou 10.662 funções, 611.704 instruções e 2.432 desconhecidas.
- Execução de 30 segundos: zero submits GNM e zero flips.

## Critérios

- Relacionar cada campo relevante do payload à expressão guest que produz os offsets e o tamanho final.
- Validar as leituras contra os 624 bytes originais, sem presumir que ponteiros derivados são offsets válidos.
- Documentar a origem da divergência e indicar a correção mínima de causa raiz para a próxima meta.
- Manter testes, build canônica e execução do Limbo como evidência; não declarar primeiro frame sem um flip observado.

## Limite

Esta meta mapeia a estrutura do payload. Não contorna a validação de tamanho e não declara primeiro frame.
