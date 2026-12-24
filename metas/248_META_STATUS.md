# Status — Meta 248

## Estado: Concluída (100%)

`VBROADCASTF128 ymm, [rip+disp32]` implementado no lifter e no emissor com replicação dos 128 bits nas metades do YMM. O opcode também aparece em funções ativas dos ELFs de PS4 e PS5.

CTest passou em 6/6 testes. Gatekeeper aprovado com cobertura PS4 97,7163% e PS5 95,5567%. Geração e compilação dos dois executáveis concluídas.

Na execução por 30 segundos, PS4 permaneceu ativo até o limite (código 124). PS5 avançou além da falha de leitura em `sub_2fdf80` e encerrou no import não resolvido `cJ2Y4E-t258#A#B` em `0x20DB918`. O próximo trabalho é investigar a ligação do export IL2CPP e manter o acompanhamento do PS4.
