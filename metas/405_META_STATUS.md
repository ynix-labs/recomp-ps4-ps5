# Status — Meta 405

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x1A8BE0` na chamada em `0x1A8663`.
- [x] Executar preflight no destino e registrar a instrução incompleta em `0x1A8CA8`.
- [x] Validar o destino guest `0x1A8BE0` no ELF.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1A8BE0`: 66 instruções decodificadas; instrução incompleta em `0x1A8CA8`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: passou pela vtable em `0x1A8663`; a instrução incompleta em `0x1A8CA8` não bloqueou o caminho observado. O novo bloqueio é `Unresolved JmpReg` em `0x1BB63E`, destino `0x1BB7BD`.
- Ainda sem submit GNM, flip ou primeiro frame.
