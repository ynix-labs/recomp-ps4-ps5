# Meta 446 — Diagnosticar a leitura fora da memória em `0x21BAF1`

## Objetivo

Identificar e corrigir a causa do acesso inválido de um byte reportado pelo Limbo em `guest_pc=0x21BAF1`, depois de resolver todos os destinos indiretos observados até aqui.

## Evidência

- A Meta 445 registrou `alvos indiretos sem registro=0`, HLE=517 e zero syscalls desconhecidas.
- O runtime terminou com `Virtual address exceeds mapped memory size: 40167957`, `guest_pc=0x21BAF1`, leitura de 1 byte.
- O código gerado para esse PC usa um acesso baseado em `ctx.regs[4]` com deslocamento `+0xC255`; a validação precisa confirmar o estado de RSP e a semântica do acesso antes de ampliar regiões de memória.
- O preflight do ELF encontra instruções incompletas/desconhecidas na região próxima; a investigação deve distinguir estado de registrador, decode/lift e mapa de memória.

## Critérios

- Capturar os registradores guest relevantes no ponto do acesso sem alterar a lógica do jogo.
- Corrigir a causa raiz com um teste de regressão direcionado.
- Rodar CTest, gerar/compilar a build canônica e medir Limbo novamente.
- Atualizar documentação e publicar no GitHub antes de seguir para a próxima meta.

## Resultado

Os bytes em `0x21BAF1` confirmaram deslocamento positivo `+0xC255`. A pilha inicial recebia apenas 4 KB até o fim do mapa; foi reservado headroom de 64 KB e o teste E2E cobre esse limite. A build passou e Limbo ultrapassou `0x21BAF1`; o próximo bloqueio é o opcode `XOR EAX, imm32` em `0x21BB23`, seguido da leitura inválida em `0x21BB25`.
