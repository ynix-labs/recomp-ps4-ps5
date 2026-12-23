# Meta 186 — `sceKernelPread` no VFS PS4/PS5

## Objetivo
Implementar leitura posicional no VFS e resolver o NID `+r3rMFwItV4` (`sceKernelPread`) para os alvos CUSA47783 e PPSA21703.

## Evidência da medição inicial
- PS4: 168/830 NIDs (97,9266% de instruções); `+r3rMFwItV4#p#n` permanece pendente.
- PS5: 175/664 NIDs (96,5671% de instruções); `+r3rMFwItV4#k#N` permanece pendente.
- A tabela aerolib confirma que `+r3rMFwItV4` corresponde a `sceKernelPread`.
- `ctest`: 5/5 aprovados antes da alteração.

## Critérios
- Ler no offset informado sem alterar a posição normal do descritor.
- Retornar número de bytes lidos ou erro, cobrindo fim de arquivo e offset inválido.
- Registrar o NID para PS4 e PS5; testar VFS/HLE, medir os dois jogos e compilar ambos os builds gerados.

> Meta criada antes das alterações e do próximo push.

## Resultado
- `VfsDevice::pread` lê por offset sem mexer no cursor usado por `read`; `sceKernelPread` copia o resultado para memória guest.
- NID `+r3rMFwItV4` resolvido em PS4 e PS5. Coverage PS4: 169/830 NIDs, 614/627 instruções (97,9266%); PS5: 176/664 NIDs, 420.290/435.231 (96,5671%).
- Testes cobrem leitura no offset, preservação do cursor, offset negativo e EOF.
- Build principal e `ctest` 5/5 passaram; executáveis gerados PS4/PS5 concluídos.
