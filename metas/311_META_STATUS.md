# Status — Meta 311

## Estado: Em andamento

## Checklist
- [x] Reproduzir o alvo indireto ausente `0x192d00` após a correção da Meta 310.
- [x] Confirmar que `sub_192d00` está ausente da geração atual e que o comando de build não encaminha seeds.
- [x] Implementar `--seed` repetível no subcomando `build` e adicionar teste unitário.
- [x] Regenerar e compilar a build única do Limbo com `--seed 0x192d00`.
- [x] Rodar CTest, cobertura e Limbo; registrar o próximo gargalo e atualizar documentação/GitHub.

## Evidência da execução
- `python tools/ynix_query.py function limbo 0x192d00 --summary` retornou `Função sub_192d00 não encontrada`.
- `python tools/ynix_query.py run limbo --seconds 15` da Meta 310 permaneceu ativo até o timeout e registrou três avisos do destino `0x192d00` em `source=0x1930bb`.
- A Meta 278 documenta a recuperação de `0x192d00` por `--seed`; a função `build_game()` atual não inclui essa opção na chamada de geração.
- A ferramenta agora aceita `--seed` repetido e encaminha os endereços à geração; o teste verifica dois seeds na chamada. `python -m unittest discover -s tools/tests -v` passou 11/11.
- `python tools/ynix_query.py build limbo --generate --seed 0x192d00 --jobs 2` terminou com código 0; o log de geração reconheceu 10.663 funções e `function limbo 0x192d00` encontrou a função.
- `ctest --test-dir build --output-on-failure` passou 6/6 em 45,55 s. Cobertura base: 10.662 funções, 611.745 instruções, 2.454 desconhecidas, 142 NIDs mapeados e 3 placeholders (145/547 resolvidos; 99,5989%).
- Execução de 15 s permaneceu ativa e avançou para três avisos de vtable em `source=0x192d26`: destinos `0x1936d0`, `0x0` e `0x1`. Sem evidência de primeiro frame.
