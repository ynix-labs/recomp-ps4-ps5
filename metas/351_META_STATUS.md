# Status — Meta 351

## Estado: Concluída (100%)

## Checklist

- [x] Medir a execução e identificar a persistência de `std::ios_base::Init::Init x500` após o vínculo de `libc.prx`.
- [x] Confirmar no código do emissor que símbolos definidos também passam pelo `NidResolver`.
- [x] Restringir o redirecionamento HLE a símbolos importados.
- [x] Adicionar teste de regressão para export definido com NID conhecido.
- [x] Executar CTest (6/6), gerar e compilar o Limbo canônico.
- [x] Executar o Limbo e medir o resultado; registrar o próximo alvo indireto.

## Medição inicial

- `ctest`: última execução confirmada antes desta meta, 6/6 aprovados.
- Python tools: última execução confirmada, 11/11 aprovados.
## Resultado

- O teste sintético confirma que o export definido `sqWytnhYdEg#o#n` mantém o corpo C++ recompilado mesmo tendo NID conhecido pelo `NidResolver`.
- CTest: 6/6 aprovados. Build canônica do Limbo: código 0.
- A execução removeu a falha de reentrada em `0x318c5`; o resumo agora é `HLE=0` e o processo termina em `0x5cfac0` com alvo indireto `0x5cfd10` não registrado.
- O gerador descobriu exatamente 20.480 funções; a Meta 352 investiga se o limite deixou esse alvo fora do registro.
- Cobertura do SELF: 609.291/611.745 instruções (99,5989%), 10.662 funções na análise sem libc vinculada.
- Ainda não há primeiro frame.
