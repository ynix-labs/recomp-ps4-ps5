# Status — Meta 380

## Estado: Concluída (100%)

- [x] Reproduzir o próximo bloqueio após a correção da Meta 379.
- [x] Mapear o slot chamado em `0x2AF7C` à relocação de `0x2F8F0`.
- [x] Confirmar a função-alvo e registrá-la no dispatcher por meio do manifesto de seeds.
- [x] Passar CTest 6/6, regenerar e compilar a build canônica e executar o Limbo.
- [x] Confirmar que o runtime passa `0x2F8F0` e avançar até o próximo destino.
- [x] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- Runtime: saída em 1,8 s com `Unresolved CallMemDisp at 0x2AF7C`.
- Destino indireto: `0x2F8F0`; vtable: `0x4F0450`; slot: `0x4F0460`.
- Primeiro frame: não confirmado.
- Runtime após a seed: avançou até `guest_pc=0x2B01E`, destino `0x2F930`, ainda sem frame.
