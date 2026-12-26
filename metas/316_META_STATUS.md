# Status — Meta 316

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `0x386930` e `0x2e4070` ao manifesto de seeds do Limbo.
- [x] Validar testes, CTest e cobertura.
- [x] Gerar/compilar uma build e executar Limbo.
- [x] Atualizar documentação e publicar no GitHub.

## Evidência da execução
- O manifesto recebeu `0x386930` e `0x2e4070`; alvos incompletos `0x386c00` e `0x386cc0` ficaram de fora. Preflight decodificou 2 e 242 instruções, respectivamente.
- Testes Python: 11/11. CTest: 6/6 em 45,35 s.
- Geração e build canônica de Limbo passaram com código 0.
- O runtime ultrapassou `0x2df3c3` e avançou até `Unresolved JmpMemDisp at 0x73077`; destino vtable `0x511d4c07da562774`. O resumo registrou 7 alvos indiretos sem registro, HLE=509 e 0 syscalls desconhecidas. Ainda sem primeiro frame.
- Cobertura estática permanece 10.662 funções, 611.745 instruções, 2.454 desconhecidas (99,5989% decodificadas), 145/547 NIDs resolvidos.
