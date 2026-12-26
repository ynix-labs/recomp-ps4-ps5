# Meta 304 — Despacho indireto e leitura inválida em `0x2fde3` no Limbo

## Objetivo
Investigar o ponteiro inválido lido durante o `call` indireto em `0x2fde3` e fazer a execução canônica avançar.

## Evidência
- A Meta 303 implementou `ADD AL, imm8` (`04 BF`) em `0x7f0c5`; a execução regenerada passa do erro anterior em `0x7f0ce`.
- A build canônica atual falha ao ler `0x56415741e58948b5` em `guest_pc=0x2fde3`, durante a chamada indireta gerada a partir de `[RAX+0x60]`.
- O resumo registrou 12 alvos indiretos não registrados; entre os eventos próximos estão destinos `0x18ba50`, `0x18c3b0`, `0x18c220`, `0x18aee0` e `0x2fb60`.
- `--preflight` decodifica `0x18ba50`, `0x18c3b0`, `0x18c220` e `0x18aee0`; `0x2fb60` permanece incompleto. Os quatro destinos decodificáveis foram adicionados como seeds.
- Após regenerar com 287 endereços e compilar, o runtime não repete a leitura fatal em `0x2fde3`; o novo estado medido é `guest_pc=0x1bb133` (endereço inválido `0x14975c798`).

## Escopo
Capturar o estado guest e o objeto usado pelo despacho em `0x2fde3`, distinguir alvo de código de vtable/ponteiro inválido, corrigir a causa mínima com teste quando aplicável e medir novamente o executável canônico.

## Critérios de conclusão
- A causa do ponteiro inválido ou do destino ausente em `0x2fde3` está identificada e tratada.
- CTest passa e a build canônica conclui.
- A execução do Limbo avança além de `0x2fde3`; o próximo estado fica documentado.
- Documentação e GitHub são atualizados.
