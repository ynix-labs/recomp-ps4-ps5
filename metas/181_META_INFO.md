# Meta 181 — Cobertura RIP-relative e libc em PS4/PS5

## Objetivo
Corrigir uma lacuna de decodificação e ampliar os HLEs libc compartilhados, validando um problema concreto em cada plataforma.

## PS4 — CUSA47783
- Baseline Meta 180: 93,9914% (657/699 instruções), 117/830 NIDs; build nativo gerado passou.
- Corrigido `MOV [RIP+disp32], imm` (`C6/C7`) e `CMP byte [RIP+disp32], imm8` (`80 /7`), usados em stores globais do jogo.
- Adicionados HLEs libc matemáticos de precisão dupla/simples, aliases POSIX com ABI Orbis compatível e NIDs Orbis reais para `sceNetInit`, `sceVideoOutRegisterBuffers` e `sceGnmSubmitCommandBuffers`.
- Resultado atual: 97,8328% (632/646), 157/830 NIDs.

## PS5 — PPSA21703
- Baseline Meta 178: 95,4509% de instruções e 132/664 NIDs.
- A mesma correção RIP-relative cobre o padrão dos stores globais; HLEs libc matemáticos compartilhados resolvem imports ativos de Prospero.
- Resultado atual: 96,1902% (421.568/438.265), 165/664 NIDs.

## Validação
- Build principal e `ctest`: 5/5 passaram.
- Projeto nativo gerado PS4: `VampireSurvivorsPS4.exe` compilado.
- Projeto nativo gerado PS5: `VampireSurvivorsPS5.exe` compilado.

## Próximo passo
PS4 já ultrapassou PS5 em cobertura de instruções; ainda faltam 8 NIDs resolvidos para igualar o total atual do PS5. Continuar com uma lacuna PS4 e uma PS5 por meta, mantendo as contagens separadas e sem confundir proporções com totais.

> Gerado na Meta 180 do Ynix Recomp PS4 & PS5.
