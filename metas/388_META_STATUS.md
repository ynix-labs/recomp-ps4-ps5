# Status — Meta 388

## Estado: Concluída (100%)

- [x] Manter a memória guest viva até as threads guest terminarem via `SyncManager::join_all_threads` no shutdown gerado.
- [x] Adicionar e passar teste de ciclo de vida das threads em `runtime_av_tests`.
- [x] Gerar e compilar a build canônica do Limbo.
- [x] Executar o Limbo por 30 segundos e medir o avanço de vídeo.
- [x] Atualizar índices e documentação e abrir a Meta 389 antes da publicação.

## Medição inicial

- Build canônico com a correção: código `0`.
- Runtime: worker `0x2F390` permaneceu ativo por 30 segundos; nenhuma exceção de thread após o entrypoint retornar.
- O teste terminou por timeout `124`; não houve resumo final nem flip confirmado.
- CTest após compilar o núcleo atualizado: `6/6` aprovado.
- `ps4recomp --coverage work/limbo/eboot.bin`: 611.704 instruções, 2.432 desconhecidas (~99,6% decodificadas).
- Primeiro frame: não confirmado; a Meta 389 rastreia as esperas do semáforo `0x1A`.
