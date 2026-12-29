# Status — Meta 428

## Estado: Concluída (100%)

- [x] Registrar `0x2164EC` no manifesto de seeds do Limbo.
- [x] Atualizar o teste de encaminhamento do manifesto cumulativo.
- [x] Rodar preflight do alvo: 34 instruções incompletas a partir de `0x216771`.
- [x] Passar o teste direcionado das ferramentas (11/11).
- [x] Regenerar/compilar a build canônica e executar o Limbo.
- [x] Atualizar documentação e publicar o estado medido no GitHub.

## Medição inicial

- CTest completo passou 6/6 na Meta 427.
- A execução do Limbo passou pelo problema de fluxo em `0x216469` e revelou `JmpReg` não registrado em `0x2164C7`, destino `0x2164EC`.

## Validação final

- A seed `0x2164EC` foi encaminhada na geração e preflight confirmou o destino no ELF.
- A build canônica regenerada compilou e linkou com sucesso.
- O runtime não repetiu o `JmpReg` de `0x2164C7`; o próximo bloqueio medido foi `Unresolved CallMemDisp at 0x1B0EC`, alvo vtable `0x39D20`.
- Preflight de `0x39D20` decodifica 107 instruções até `0x39D8A`. Ainda não há primeiro frame.
