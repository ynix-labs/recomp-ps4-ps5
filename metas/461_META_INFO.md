# Meta 461 — Implementar `VROUNDSD` em `0x245FD0`

## Objetivo

Decodificar e emitir `VROUNDSD` (`VEX.128.66.0F3A.W0 0B /r ib`) no Limbo PS4 para evitar o desalinhamento que atualmente termina em uma escrita inválida em `guest_pc=0x245FDC`.

## Evidência

- Após a Meta 460, CTest passou 6/6 e a build canônica compilou com código 0.
- O runtime passou pelo stack check em `0x5B3016` e terminou com escrita fora da memória: endereço `0x3FE0000000000000`, `guest_pc=0x245FDC`.
- `ps4recomp --preflight work/limbo/eboot.bin 245fd0` reporta bytes `C4 E3 79 0B C0 01 C5 FB` e instruções desconhecidas nessa região.
- `C4 E3 79 0B C0 01` é `VROUNDSD xmm0, xmm0, xmm0, 1`; `VROUNDSD` usa opcode `0B` e um imediato de controle de arredondamento.
- O C++ atual trata `0xC4` como byte desconhecido e decodifica os bytes seguintes como instruções separadas, permitindo execução desalinhada até `0x245FDC`.

## Critérios

- Decodificar `VROUNDSD` register e memory forms, incluindo o byte imediato e operandos VEX.
- Emitir a operação de arredondamento com seleção do modo via imediato e preservar as lanes superiores do operando `vvvv`.
- Adicionar testes unitários para decode, imediato e emissão; CTest completo deve passar 6/6.
- Regenerar e compilar a build canônica do Limbo, executar o runtime e confirmar que passa por `0x245FD0`.
- Atualizar documentação e publicar no GitHub.
