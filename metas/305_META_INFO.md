# Meta 305 — Leitura inválida em `0x1bb133` no bootstrap do Limbo

## Objetivo
Identificar por que o método recompilado lê um ponteiro inválido em `guest_pc=0x1bb133` depois que os seeds da Meta 304 fizeram a execução passar por `0x2fde3`.

## Evidência
- O runtime falha ao ler `0x14975c798` em `guest_pc=0x1bb133`, com acesso de 4 bytes.
- O resumo registra destinos de vtable inconsistentes, incluindo `vtable=0x18cad0` e alvos que correspondem a bytes de código (`0x56415741e5894855`, `0x841f0f`).
- A Meta 302 confirmou que `White.gnf` é servido pelo pacote interno no offset físico `0x1240ca2` e começa com `GNF `; é necessário distinguir a leitura do recurso de uma corrupção de objeto/vtable posterior.
- O GDB parou no acesso de `sub_1baf20`: `RBX=0x78de90`, `RCX=0x5245204c` (bytes ASCII `L ER`), usados como base/índice da leitura. O resumo também mostrava chamadas de vtable para `0x18d2d0`, `0x18d1c0` e `0x2c870` sem registro.
- Adicionar esses três destinos como seeds fez a execução passar por `0x1bb133`; o próximo erro observado foi `0xffffffffffffffe0` em `guest_pc=0x1932e3`.

## Escopo
Rastrear o método em `0x1bb133`, verificar o objeto e a vtable usados, correlacionar o acesso com a leitura de `White.gnf` e corrigir a causa mínima com teste quando aplicável.

## Critérios de conclusão
- A origem do ponteiro inválido em `0x1bb133` está identificada e tratada.
- CTest passa e a build canônica conclui.
- O Limbo avança além de `0x1bb133`; o próximo estado fica documentado.
- Documentação e GitHub são atualizados.
