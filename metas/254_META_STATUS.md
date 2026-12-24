# Status — Meta 254

## Estado: Concluída (100%)

### PS4

- [x] Implementado e testado `IMUL r, r/m` (`0F AF`) para registrador, memória e endereço RIP-relativo.
- [x] Regenerado e compilado o executável PS4. A execução avançou até o import não resolvido `2Tb92quprl0#p#n` em `0x1C60908`, registrado como próximo gargalo da Meta 255.

### PS5

- [x] Implementado e testado `ADD RAX, imm32` e `SUB AL, R15B` identificados no caminho inicial.
- [x] Corrigido o corte de `sub_2b96af0`: o código foi regenerado sem truncamento, compilado, e a execução ultrapassou a falha de canário.
- [x] A execução avançou pelos módulos e chegou ao acesso inválido em `sub_2b9da30`; o endereço observado foi `0x48535641e5890019`. Esse bloqueio passa para a Meta 255.

### Validação compartilhada

- [x] CTest 6/6 após as alterações do lifter.
- [x] PS5 gerado e compilado antes do PS4; PS4 também gerado e compilado depois, sem builds simultâneos.
- [x] Cobertura medida: PS5 98,2183% (+2,9113 pontos) e PS4 99,2941% (+4,1704 pontos) contra os snapshots anteriores.
- [x] Scanner adicional: PS5 20.480 funções / 171.922 instruções desconhecidas; PS4 13.241 funções / 44.412 instruções desconhecidas.
- [x] `tools/list_imports.py` corrigido e validado ao identificar o NID ausente do PS4.
