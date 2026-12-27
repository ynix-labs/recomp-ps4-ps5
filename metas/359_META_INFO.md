# Meta 359 — Emitir `MOV [mem16], Sreg` no lifter x86-64

## Objetivo

Decodificar e emitir `MOV [RDI+0xE8], CS` (`8C 8F E8 00 00 00`) observado no bootstrap de Limbo em `guest_pc=0x5C8444`, preservando o alinhamento das instruções seguintes.

## Evidência

- A execução atual passa por `FXSAVE` em `0x5C8416` e por `PUSHFQ`/`POP` em `0x5C8433`–`0x5C8439`.
- O C++ gerado marca `0x5C8444` e `0x5C8445` como `db` e interpreta o byte `E8` em `0x5C8446` como chamada relativa, produzindo o destino inválido `0xFFFFFFFF8C5C844B`.
- Os bytes do segmento executável gerado a partir do SELF, na base `0x574000` e deslocamento `0x150444`, são `8C 8F E8 00 00 00`; eles codificam `MOV word ptr [RDI+0xE8], CS`.

## Escopo

Adicionar estado guest para o seletor CS, decodificação do opcode `8C /r` com destino em memória, emissão da gravação de 16 bits e testes focados na codificação real de Limbo.

## Critérios de conclusão

- O alvo `8C 8F E8 00 00 00` decodifica como uma única instrução de seis bytes e grava o seletor CS no endereço `[RDI+0xE8]`.
- Testes cobrem decode e emissão.
- CTest, build canônica do Limbo e runtime CLI são registrados; o runtime deve avançar além de `0x5C8444` ou revelar o próximo bloqueio preciso.
- Não declarar primeiro frame sem evidência direta.
