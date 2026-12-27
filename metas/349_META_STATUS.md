# Status — Meta 349

## Estado: Concluída (100%)

## Checklist
- [x] Capturar a pilha do processo que aborta em `std::thread::~thread()` / `ThreadState::~ThreadState()`.
- [x] Confirmar que o caminho normal de destruição não chama o join existente em `reset_for_tests()`.
- [x] Adicionar encerramento ordenado das threads na destruição do singleton.
- [x] Adicionar teste de saída com thread guest terminada e ainda joinable.
- [x] Rodar build e CTest; reconstruir e executar a build canônica única do Limbo.
- [x] Atualizar documentação e publicar a meta no GitHub.

## Medições

- Limbo reproduz a leitura guest inválida em `guest_pc=0x318c5` após `sceVideoOutOpen` e `sceVideoOutAddFlipEvent`.
- A captura de pilha antes da correção mostrou `std::thread::~thread()` chamando `std::terminate` durante a destruição de `SyncManager::ThreadState`.
- O destrutor agora retira as threads do mapa sob lock e faz `join()` depois de liberar o lock, antes que os campos do singleton sejam destruídos.
- `test_recomp` deixa uma thread curta sem `join_thread`; CTest passou 6/6, incluindo a saída normal do processo de teste.
- A build canônica do Limbo terminou com código 0. A execução termina com código 1 e registra o erro guest em `0x318c5`, sem `std::terminate`; a causa guest segue aberta na Meta 348.
- A leitura guest permanece sendo investigada separadamente na Meta 348.
