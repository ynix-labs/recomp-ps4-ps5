# Meta 311 — Preservar seeds no build do Limbo

## Objetivo
Permitir que `tools/ynix_query.py build ... --generate` encaminhe um ou mais `--seed` ao `ps4recomp`, para que uma regeneração não remova funções dinâmicas necessárias pelo runtime.

## Evidência inicial
- Após a Meta 310, a execução ficou ativa além de `0x1bb133`, mas reportou três chamadas indiretas sem registro de `source=0x1930bb` para `guest=0x192d00`.
- `python tools/ynix_query.py function limbo 0x192d00 --summary` confirmou que `sub_192d00` não está na geração atual.
- A Meta 278 já registrou que `--seed 0x192D00` recupera essa função e remove esse aviso. Porém `build_game()` não encaminha seeds durante geração Limbo, então uma regeneração pela ferramenta volta a omitir o alvo.
- Depois de encaminhar a seed pelo build, `sub_192d00` foi gerada e a execução avançou até a vtable de `source=0x192d26`, com alvos `0x1936d0`, `0` e `1` ainda sem registro.

## Escopo
Adicionar opção repetível `--seed <hex-address>` ao subcomando `build` e encaminhar os endereços ao gerador para qualquer alvo; testar a montagem da chamada e regenerar/compilar a única build canônica do Limbo com seed `0x192d00`.

## Critérios de conclusão
- A CLI aceita um ou vários `--seed` no subcomando `build`.
- Teste unitário confirma que os seeds são repassados como argumentos `--seed 0x...` ao `ps4recomp`.
- A build canônica do Limbo contém `sub_192d00`; a execução registra o próximo gargalo sem regredir para `0x1bb133`.
- CTest, cobertura do SELF, resultado de execução, documentação e publicação no GitHub são atualizados.
