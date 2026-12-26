# Status — Meta 291

## Estado: Concluída

## Checklist
- [x] Registrar falha de memória em `guest_pc=0x7f0ce` e resumo de 12 destinos indiretos pendentes.
- [x] Inspecionar a sequência: `--preflight` iniciado em `0x7f0c5` valida `MOV R15, imm64`; o projeto gerado tinha `db` e desalinhava o bloco.
- [x] Forçar a descoberta do alvo `0x7f0c5` e incluir os 11 destinos únicos observados como seeds.
- [x] Confirmar que a leitura em `0x7f0ce` desapareceu e destinos pendentes caíram de 12 para 3.
- [x] Adicionar teste direcionado de `MOV R15, imm64` com REX.X.
- [x] Executar CTest (6/6), regenerar e executar Limbo; novo bloqueio em `0x17bf47`.
- [x] Atualizar documentação e publicar no GitHub.
