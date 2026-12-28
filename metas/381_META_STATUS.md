# Status — Meta 381

## Estado: Concluída (100%)

- [x] Reproduzir o bloqueio seguinte após a Meta 380.
- [x] Confirmar `0x2F930` na relocação da slot `0x4F0468`.
- [x] Registrar o destino pelo manifesto de seeds e confirmar que o runtime passa a chamada.
- [x] CTest raiz 6/6, build canônica concluída e execução do Limbo concluída sem chamada indireta pendente.
- [x] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- Runtime: saída em 1,8 s com `Unresolved JmpMemDisp at 0x2B01E`.
- Destino indireto: `0x2F930`; vtable: `0x4F0450`; slot: `0x4F0468`.
- Primeiro frame: não confirmado.
- Execução após a seed: encerrou com RAX=0, `alvos indiretos sem registro=0`, ainda sem frame; 119 logs incluíram avisos de callbacks guest de saída não registrados.
