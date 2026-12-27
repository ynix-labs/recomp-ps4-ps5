# Status — Meta 350

## Estado: Concluída (100%)

## Checklist

- [x] Criar a meta antes de alterar o repositório remoto.
- [x] Confirmar a ordem de publicação tardia em `sub_289d0` e a reentrada em `sub_31880`.
- [x] Testar a publicação antecipada isolada de `0x516e28` no C++ gerado local.
- [x] Capturar o caminho seguinte: `sub_47210` chama `sub_2afe0` com `RDI=0`, associado ao global separado `0x515260`.
- [x] Remover o experimento e reconstruir/rodar o binário canônico.
- [x] Rodar CTest e medir novamente a cobertura do SELF.
- [x] Identificar e corrigir a causa demonstrada no código-fonte do projeto; ver Meta 351.
- [x] Atualizar documentação e publicar a meta no GitHub.

## Medições iniciais

- Build canônico Limbo: concluída em 27/12/2026.
- CTest: 6/6 aprovado após a investigação.
- Cobertura SELF: comando `ps4recomp --coverage work/limbo/eboot.bin` concluído; cobertura registrada anteriormente em 609.291/611.745 instruções (99,5989%).
- Execução canônica: termina com código 1 por leitura guest inválida em `guest_pc=0x318c5`; ainda sem primeiro frame.
- Aviso Vulkan: `shaderBinarySize 624 is not equal to Program size 8720`.
- Experimento isolado (somente `0x516e28`): a execução ficou ativa por 15 s, sem erro de runtime no log; GDB capturou `sub_2afe0 <- sub_47210 <- sub_31880` e os registradores guest mostraram `RDI=0` em `sub_2afe0`.
- Esse resultado não demonstra progresso gráfico nem primeiro frame. O estado aponta para outro global ainda nulo, `0x515260`; não há prova de que ele deva receber o mesmo ponteiro de `0x516e28`.
- O experimento foi removido do C++ gerado. A build canônica recompilou com código 0 e voltou a reproduzir `guest_pc=0x318c5` (execução com código 1).
- A execução canônica após remover o experimento reproduziu `guest_pc=0x318c5` e o aviso de shader 624/8720; ainda sem primeiro frame.
- A Meta 351 comprovou que o vínculo estático de `libc.prx` era sobrescrito pelo mapeamento HLE aplicado incorretamente a símbolos definidos. Após corrigir isso, o HLE caiu para zero e o Limbo avançou até o próximo destino indireto não registrado, `0x5cfd10`.
