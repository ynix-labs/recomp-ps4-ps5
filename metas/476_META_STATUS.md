# Status — Meta 476

## Estado: Concluída (100%)

- [x] Identificar `m5-2bsNfv7s` como `scePthreadCondattrInit`.
- [x] Confirmar o NID de init e a chamada subsequente de destroy.
- [x] Implementar init/destroy para o atributo opaco com validação de ponteiro.
- [x] Testes do resolver e lifecycle; CTest passou 6/6.
- [x] Build canônica `limbo: 0`; runtime passou init/destroy e avançou ao próximo import.
- [x] Atualizar docs e criar Meta 477 antes da publicação.

## Resultado medido

- Runtime: submit+flip e `sceGnmSubmitDone` continuam executando. Novo bloqueio: `-Wreprtu0Qs#n#l` em `0x511AD8`, `scePthreadAttrSetdetachstate`; sem frame confirmado.
