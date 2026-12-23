# Status — Meta 181

## Estado: Parcial — melhorias em PS4 e PS5 concluídas, paridade de NIDs PS4 pendente

### PS4 — CUSA47783
- [x] Decodificar stores RIP-relative `C6/C7` e compare imm8 RIP-relative.
- [x] Resolver HLEs libc math, aliases POSIX seguros e três NIDs Orbis já suportados pelo runtime.
- [x] Coverage: 97,8328% (632/646); 157/830 NIDs.
- [x] Build nativo gerado concluído.

### PS5 — PPSA21703
- [x] Receber correção de decode RIP-relative e HLEs libc compartilhados.
- [x] Coverage: 96,1902% (421.568/438.265); 165/664 NIDs.
- [x] Build nativo gerado concluído.

### Verificação
- [x] Build principal.
- [x] `ctest`: 5/5.
- [ ] Resolver mais 8 NIDs PS4 para alcançar o total atual do PS5; retomar categoria iostream depois.
