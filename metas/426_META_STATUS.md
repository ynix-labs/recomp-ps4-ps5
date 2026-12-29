# Status — Meta 426

## Estado: Concluída (100%)

- [x] Registrar `0x2F45D0` no manifesto cumulativo do Limbo.
- [x] Atualizar o teste que verifica o encaminhamento de seeds ao gerador.
- [x] Confirmar no ELF que o alvo `0x2F45D0` existe; preflight aponta instruções incompletas a partir de `0x38AF90`.
- [x] Executar teste direcionado do manifesto e encaminhamento de seeds (11/11).
- [x] Regenerar e compilar a build canônica e executar o Limbo para medir o próximo bloqueio.
- [x] Atualizar a documentação e publicar o estado medido no GitHub.

## Medição inicial

- O runtime da build canônica recém-validada chegou a `Unresolved CallMemDisp at 0x29DB1`, destino `0x2F45D0`.
- O preflight de `0x2F45D0` reportou 12 instruções incompletas, com primeiro endereço `0x38AF90`.
- A nova geração encontrou 20.480 funções e a build canônica compilou/linkou com sucesso.
- O runtime passou pelo caminho do alvo e parou numa leitura inválida com `guest_pc=0x216469`. O C++ gerado mostra um call de 5 bytes em `0x216465` seguido indevidamente por instruções sobrepostas em `0x216466–0x216469`, antes do retorno correto em `0x21646A`.
- Não houve confirmação de submit GNM, flip ou primeiro frame. A falha de fluxo após call foi transferida para a Meta 427.
