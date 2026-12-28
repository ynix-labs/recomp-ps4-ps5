# Status — Meta 378

## Estado: Concluída (100%)

- [x] Medir o estado após a Meta 377: CTest 6/6, build canônica código 0 e chamada gerada para `scec_malloc`.
- [x] Confirmar execução até `sceVideoOutOpen` e `sceVideoOutAddFlipEvent`, sem primeiro frame.
- [x] Localizar a leitura inválida em `guest_pc=0x318c5` e o endereço `0x6365786562696c8f`.
- [x] Confirmar por GDB a pilha `sub_289d0` → `sub_46d60` → `sub_31880` e os globals nulos na entrada.
- [x] Adicionar uma publicação antecipada declarativa limitada ao callsite `0x28a0b` → `0x46d60` e cobrir a ordem de emissão em teste.
- [x] Passar CTest, medir cobertura, regenerar/compilar o Limbo e confirmar execução além de `0x318c5`.
- [x] Registrar `0x515260` nulo como o próximo estado de inicialização a investigar na Meta 379; ainda sem primeiro frame.

## Medições iniciais

- CTest raiz: 6/6 aprovados.
- Build canônica Limbo: código 0; `Limbo.exe` atualizado em 28/12/2026 às 02:49.
- CTest raiz: 6/6 aprovados, incluindo teste de publicação antes do callsite e manifesto Python.
- Cobertura do SELF: 609.272/611.704 instruções (99,6024%), 10.662 funções descobertas e 149/547 imports resolvidos.
- C++ gerado em `0x28a0b`: grava `ctx.regs[3]` em `0x516e28` antes de chamar `sub_46d60`; a instrução guest original `0x28a17` continua gravando o global depois do retorno.
- Execução canônica: continuou ativa por 20 segundos (código 124 do limite), sem erro de runtime; esse resultado não comprova frame.
- GDB confirmou a pilha até `sub_47210`, com `0x516e28=0x2802520` e `0x515260=0`; o bloqueio de `0x318c5` foi ultrapassado e o próximo estado está na Meta 379.
- Aviso gráfico adicional: `shaderBinarySize 624 is not equal to Program size 8720`.
