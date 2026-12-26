# Status — Meta 280

## Estado: Concluída

## Checklist
- [x] Capturar endereço do objeto, ponteiro de vtable e slot virtual em `0x192D26`: `this=0x570010`, vtable `0x280700`, slot `0x280710`.
- [x] Inspecionar o caminho do escritor: `sub_199180` altera `0x570010` por uma escrita de 4 bytes em `0x570011`.
- [x] Confirmar a causa: `MOV CL, DL` em `0x19928C` era desconhecido, então `0xD1` foi lido como `SAR [RBX+1], 1`, alterando `0x500E00` para `0x280700`.
- [x] Implementar `MOV r8,r8` no lifter/emissor, preservando os outros bits; `scePthreadCreate` também passa a reservar e inicializar TLS próprio para cada thread guest.
- [x] Rodar CTest (6/6), regenerar com seeds `0x192D00` e `0x1936D0`, e compilar Limbo.
- [x] Executar: zero alvos indiretos sem registro e zero syscalls desconhecidas; processo ainda ativo, sem janela/primeiro frame.
- [x] Atualizar documentação e registrar a investigação seguinte na Meta 281.
- [ ] Publicar no GitHub.
