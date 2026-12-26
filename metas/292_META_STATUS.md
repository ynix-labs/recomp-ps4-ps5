# Status — Meta 292

## Estado: Concluída

## Checklist
- [x] Registrar leitura inválida `0xffffcaff` em `guest_pc=0x17bf47` e três alvos indiretos pendentes.
- [x] Comparar a saída gerada e o preflight em `0x17bf43`.
- [x] Adicionar correção ao lifter/emitter para XOR register-memory com SIB, `REX.B` e endereço RIP-relative.
- [x] Adicionar teste direcionado para `XOR ESI, [R10+RCX*8+0x1800]`.
- [x] Regenerar com seed em `0x17bf43` e destinos indiretos plausíveis.
- [x] CTest passou 6/6.
- [x] Regenerar/executar Limbo: passou de `0x17bf47`; alvos indiretos pendentes chegaram a zero.
- [x] Atualizar documentação e publicar no GitHub.
