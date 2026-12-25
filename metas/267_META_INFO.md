# Meta 267 — `ADD` RIP-relative em `sub_193020`

## Objetivo
Decodificar e emitir `ADD r64, qword ptr [RIP+disp32]` em `0x19303C`, para impedir o desalinhamento que leva a uma leitura inválida durante a inicialização do Limbo.

## Escopo técnico
- Implementar a forma `48 03 05 disp32` com endereço RIP-relative calculado a partir do fim da instrução.
- Adicionar teste de decodificação e emissão, incluindo o alvo calculado.
- Compilar, passar `ctest`, regenerar/recompilar o Limbo e executar para medir o próximo bloqueio.

## Critério de conclusão
A instrução em `0x19303C` não é mais marcada como desconhecida, as seis suítes passam, e o Limbo avança além da leitura inválida em `sub_193020`.
