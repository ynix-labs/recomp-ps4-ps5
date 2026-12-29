# Status — Meta 460

## Estado: Concluída (100%)

- [x] Capturar a leitura inválida em `guest_pc=0x5B3016` e corrigir a interpretação do host return address.
- [x] Corrigir o rebase do módulo: base `0x574000`, alvo local `0x3EF80`.
- [x] Identificar `C5 FB 5D C9` em `0x3EFFE` como `VMINSD xmm1, xmm0, xmm1`.
- [x] Implementar decode/emissão escalar VEX de min/max e teste unitário.
- [x] Confirmar o decode de `VMINSD` em `0x5B2FFE`, depois do rebase de `libc.prx`.
- [x] Rodar CTest 6/6, regenerar/compilar a build canônica (código 0) e executar Limbo.
- [x] Confirmar que o runtime passa pelo stack check em `0x5B3016`.
- [x] Atualizar documentação e publicar junto da próxima versão validada.

## Medição inicial

- Meta 459: tools 14/14; CTest 6/6; build canônica código 0; alvos indiretos sem registro=0.
- Runtime antes da correção: leitura inválida `0xFFFFFFFFFFFFFFF8`, `guest_pc=0x5B3016`.
- Após a correção: runtime passou pelo stack check e avançou até `guest_pc=0x245FDC`; novo erro de escrita em `0x3FE0000000000000`.
- Build canônica em `games/build/standalone/Limbo/build/Limbo.exe`, gerada e compilada com código 0; CTest passou 6/6.
- Ainda sem submit GNM, flip ou primeiro frame confirmado. A Meta 461 investiga o opcode VEX desconhecido em `0x245FD0`.
