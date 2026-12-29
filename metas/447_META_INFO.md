# Meta 447 — Implementar `XOR EAX, imm32` em `0x21BB23`

## Objetivo

Decodificar e emitir a forma de opcode `0x35` (`XOR EAX, imm32`) para preservar o fluxo de Limbo após a leitura inválida em `0x21BB25`.

## Evidência

- A Meta 446 corrigiu o headroom da pilha e Limbo passou por `0x21BAF1`.
- O runtime agora para em `guest_pc=0x21BB25` com endereço inválido `0xFFFF49F9`.
- O preflight aponta bytes `35 FF FF 00 00` em `0x21BB23`, que formam `XOR EAX, 0xFFFF`; o lifter emite bytes desconhecidos e se desalinha em `0x21BB25`.

## Critérios

- Decodificar o opcode accumulator-immediate com largura 32 bits, respeitando prefixo `REX.W` se presente.
- Emitir resultado e flags conforme XOR de 32 bits.
- Adicionar teste unitário para decode, comprimento, valor e emissão.
- Rodar CTest, gerar/compilar a build canônica, executar Limbo e documentar o próximo bloqueio.
