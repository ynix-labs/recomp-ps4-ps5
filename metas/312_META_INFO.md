# Meta 312 — Recuperar o destino da vtable `0x1936d0`

## Objetivo
Adicionar a função dinâmica `0x1936d0` à geração do Limbo para resolver o primeiro alvo ausente da vtable chamada em `0x192d26`.

## Evidência inicial
- Depois de gerar com `--seed 0x192d00`, o Limbo passa pelo destino indireto anterior e permanece ativo por 15 s.
- O runtime registra em `source=0x192d26`, objeto `0x1570010`, vtable `0x500e00`, os destinos `0x1936d0`, `0` e `1` sem registro.
- `python tools/ynix_query.py function limbo 0x1936d0 --summary` confirma que a função não está na geração atual.
- A Meta 280 já registrou `0x1936d0` como seed necessário para a inicialização do Limbo.
- Resultado: com as duas seeds, a execução não reporta mais `0x1936d0`, nem os valores `0`/`1` dessa chamada. Avança até leitura inválida `0xb060c367` em `guest_pc=0x2486c1`; 12 destinos indiretos sem registro incluem seeds históricos `0x18ba50`, `0x18c3b0`, `0x18c220`, `0x18aee0`, `0x1b7ca0` e `0x2e7b20`.

## Escopo
Regenerar e compilar a única build canônica com as seeds `0x192d00` e `0x1936d0`; verificar o despacho e identificar se os alvos `0` e `1` permanecem depois da função resolvida.

## Critérios de conclusão
- `sub_1936d0` aparece no índice de funções da build canônica e o aviso desse alvo desaparece.
- O Limbo passa além de `0x192d26` ou uma causa nova fica reproduzida com evidência suficiente para a próxima meta.
- CTest, cobertura, execução normal e estado de primeiro frame são medidos; documentação atualizada e push ao GitHub.
