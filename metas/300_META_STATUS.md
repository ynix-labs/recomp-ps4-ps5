# Status — Meta 300

## Estado: Concluída (100%)

## Checklist
- [x] Capturar a falha em `guest_pc=0x1a62fd` e localizar o dereference em `[RDI+0x28]`.
- [x] Relacionar a função `0x1a62f0` à chamada indireta em `0x3bf39`.
- [x] Capturar `RCX=8` na chamada que falhava em `0x1a62fd`.
- [x] Semear `0x1baf20` e demais destinos decodificáveis; o erro em `0x1a62fd` desapareceu.
- [x] Confirmar zero destinos indiretos sem registro. O runtime avançou para leitura inválida em `guest_pc=0x1bb133`.
- [x] Atualizar documentação e abrir a Meta 301.
