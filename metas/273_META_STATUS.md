# Status — Meta 273

## Estado: Concluída (100%)

## Checklist
- [x] Reexecutar o Limbo compilado com os assets locais.
- [x] Confirmar o mapeamento esparso de `[0, 0x40000000)` e a escrita `0x3FFFFFF0`, tamanho 8, em `sub_199180`.
- [x] Rastrear a string inválida até o vetor vazio passado por `sub_189720`.
- [x] Corrigir `REX.B` em `MOV r/m, imm32` e adicionar teste para `41 C7 47 08 ...`.
- [x] Passar CTest (6/6) e recompilar o executável do Limbo.
- [x] Executar novamente: o erro de `/libexec` foi eliminado; o runtime avançou até um import libc pendente.
