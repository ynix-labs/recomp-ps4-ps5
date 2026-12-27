# Meta 349 — Encerrar threads guest antes de destruir o runtime

## Objetivo

Evitar que `SyncManager` destrua objetos `std::thread` ainda joinable quando a execução do jogo termina, removendo o aborto do processo host e preservando o resultado real do runtime.

## Evidência

- Captura de pilha após o encerramento do Limbo aponta para `std::thread::~thread()` e `SyncManager::ThreadState::~ThreadState()`.
- `SyncManager::reset_for_tests()` já retira as threads do mapa e faz `join()`, mas a destruição normal do singleton não aplica esse ciclo de vida.
- O aborto aparece junto da leitura inválida do guest em `guest_pc=0x318c5`; esta meta corrige o aborto host e mantém a falha guest separada.

## Escopo

Implementar o encerramento ordenado das threads guest restantes na destruição de `SyncManager`. Adicionar teste que deixa uma thread curta terminar sem chamar `join_thread`, executar CTest e reconstruir/executar Limbo.

## Critérios de conclusão

- A destruição de `SyncManager` faz join de todas as threads restantes sem destruir estado antes do término.
- Um teste cobre o caminho de destruição com uma thread guest terminada e ainda joinable.
- Build e CTest passam; a execução do Limbo não termina em `std::terminate` por `ThreadState` joinable.
- Documentação atualizada e publicada no GitHub, mantendo explícita a falha guest remanescente se ainda ocorrer.
