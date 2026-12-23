# Meta 15 — Info: Modo Dev no VFS (Sem Criptografia) & Threads Reais (`scePthreadCreate`)

> Índice: [Metas](README.md) | Status: [15_META_STATUS](15_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Endereçar os dois principais gargalos para validar jogos 2D reais rapidamente:
1. Permitir que o `VfsDevice` monte uma pasta local solta (`/app0`) sem criptografia em modo de desenvolvimento (mantendo o `.pak` criptografado para distribuição final).
2. Implementar criação e espera real de *threads* (`scePthreadCreate`, `scePthreadJoin`, `scePthreadSelf`) para jogos que separam áudio, física e renderização em *threads* distintas.

## Escopo Planejado
- `VfsDevice::mount_directory(local_dir)` para leitura direta sem criptografia em ambiente de testes.
- Gerenciamento de *threads* (`std::thread`) no `SyncManager` + stubs `scePthreadCreate` / `scePthreadJoin` / `scePthreadSelf` no `orbis_hle` e `NidResolver`.
- Testes automatizados no `vfs_pak_tests` e `runtime_av_tests`.
