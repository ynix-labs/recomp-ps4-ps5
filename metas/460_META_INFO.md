# Meta 460 — Implementar VEX `VMINSD` em `libc.prx`

## Objetivo

Implementar `VMINSD` (`VEX.128.F2.0F 5D /r`) identificado nos bytes `C5 FB 5D C9` do módulo `libc.prx`, para manter o decode alinhado e evitar que o runtime siga instruções incorretas até a leitura inválida no stack check.

## Evidência

- A Meta 459 adicionou `0x245DF0`; a build canônica compilou e CTest passou 6/6.
- O runtime passou a informar `alvos indiretos sem registro=0` e chamou a função linkada de `libc.prx` em `0x5B2F80`.
- O erro final foi leitura em `0xFFFFFFFFFFFFFFF8` com `guest_pc=0x5B3016`; o número `read caller=2094302` é um offset do executável host, não um endereço guest.
- O linker posiciona `libc.prx` em `0x574000`; portanto `0x5B2F80` corresponde ao endereço local `0x3EF80` no PRX.
- O preflight em `0x3EF80` encontra o opcode desconhecido em `0x3EFFE`: `C5 FB 5D C9`, que é `VMINSD xmm1, xmm0, xmm1`.
- A função entrou com RBP válido no GDB; o C++ gerado decodifica bytes após `0x3EFFE` como instruções incorretas e alcança o stack check em `0x5B3016` depois de restaurar RBP.

## Critérios

- Decodificar e emitir `VMINSD`/`VMINSS` register e memory forms, preservando as lanes escalares VEX corretamente.
- Adicionar teste unitário para decode, seleção do segundo operando em igualdade/NaN e lanes superiores.
- Confirmar que o preflight avança além de `0x3EFFE` e que o runtime passa pelo stack check.
- Regenerar/compilar a build canônica, rodar CTest e executar Limbo.
- Atualizar documentação e publicar a meta no GitHub.
