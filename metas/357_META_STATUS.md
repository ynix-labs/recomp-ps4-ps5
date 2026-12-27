# Status — Meta 357

## Estado: Em andamento

## Checklist

- [x] Correlacionar guest `0x5C8416` com offset `0x54416` de `libc.prx`.
- [x] Identificar os bytes `0f ae 87 20 01 00 00` como `FXSAVE [RDI+0x120]`.
- [ ] Implementar FXSAVE/FXRSTOR no lifter, emissor e estado do CPU.
- [ ] Adicionar testes direcionados para a imagem FXSAVE e round-trip.
- [ ] Rodar CTest, regenerar e compilar a build canônica.
- [ ] Executar Limbo, atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Build canônica: código 0; CTest: 6/6.
- Runtime: o import TLS passou; leitura inválida em `guest_pc=0x5c8418` após o `FXSAVE` não decodificado em `0x5c8416`.
- Ainda sem primeiro frame.
