# Meta 330 — Emitir destinos da jump table `0x1bafb8`

## Objetivo
Registrar e emitir os seis blocos selecionados pela jump table em `0x1bafb8`, mantendo a interpretação signed dos offsets relativos à base `0x1bb19c`.

## Evidência inicial
- A Meta 329 semeou `0x18cf70`; a execução avançou até `Unresolved JmpReg at 0x1BAFB8`.
- O C++ gerado calcula `RCX = base + sign_extend(read32(base + index*4))`, com base `0x1bb19c`.
- A tabela tem seis entradas de 32 bits: `-0x1e2`, `-0x1b6`, `-0x18a`, `-0x171`, `-0x15c` e `-0x12a`.
- Os destinos calculados são `0x1bafba`, `0x1bafe6`, `0x1bb012`, `0x1bb02b`, `0x1bb040` e `0x1bb072`. O runtime já observou `0x1bafba` e `0x1bb012` em duas execuções.
- Esses destinos são blocos da função `0x1baf20`, não funções independentes conhecidas no C++ gerado. O primeiro seed isolado não cobriu os demais cases; por isso esta meta registra todos os destinos da mesma tabela.
- Com os seis destinos no manifesto, a execução passou pelo despacho em `0x1bafb8` e chegou ao novo salto por registrador em `0x1bb63e`, destino `0x1bb678`.

## Escopo
Adicionar os seis destinos básicos ao manifesto para que o despachante registre todos os cases, regenerar e compilar uma build única do Limbo, executar e avaliar a passagem pela tabela.

## Critérios de conclusão
- Todos os seis destinos calculados são emitidos e o runtime passa pelo despacho, revelando o próximo bloqueio.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
