# AGENT.md — Protocolo de Execução Contínua (Ynix Recomp PS4)

Este documento define as diretrizes operacionais obrigatórias para qualquer agente trabalhando no repositório **Ynix Recomp PS4**.

---

## 1. Objetivo do Projeto
Construir um **recompilador estático (Static Recompiler)** modular em **C++20** capaz de ler pacotes `.pkg` e executáveis `ELF64` / `SELF` (x86-64) do PlayStation 4 e convertê-los em projetos **C++20 nativos de PC** vinculados a um *runtime* HLE do Orbis OS (`orbis_runtime`).

---

## 2. Regra de Execução das Metas (Início ao Fim, Sem Parar)
1. **Descoberta Automática:** Ao iniciar uma sessão, consulte [metas/README.md](metas/README.md) e identifique a primeira meta com estado `Pendente` ou `Em Andamento`.
2. **Leitura Prévia:** Leia obrigatoriamente o par `metas/XX_META_INFO.md` e `metas/XX_META_STATUS.md` da meta ativa, além dos arquivos relevantes em [docs/README.md](docs/README.md).
3. **Execução Contínua:** Execute **todos** os itens da meta ativa do início ao fim, sem interromper para pedir confirmação entre subtarefas, até que:
   - Todos os arquivos e módulos planejados estejam implementados;
   - A compilação (`cmake --build build`) termine sem erros;
   - Todos os testes automatizados (`ctest --test-dir build --output-on-failure`) passem 100%.
4. **Encerramento da Meta:** Somente após build + testes verdes:
   - Marque todos os itens em `metas/XX_META_STATUS.md` como `[x]` e atualize o estado para `Concluída (100%)`.
   - Atualize a tabela em [metas/README.md](metas/README.md).
   - Atualize a documentação técnica em `docs/` caso novos comandos, módulos ou APIs tenham sido adicionados.
   - **Sincronização GitHub Obrigatória:** A cada alteração relevante ou meta concluída, faça `git add`, `git commit` descritivo e `git push origin main` para manter o repositório (`ynix-labs/ynix-recomp-ps4`) sempre atualizado.
5. **Atualização e Criação de Novas Metas:**
   - Metas existentes podem ser **atualizadas** a qualquer momento com novos requisitos em `metas/XX_META_INFO.md` e `metas/XX_META_STATUS.md`. Caso uma meta já concluída receba novos itens pendentes, seu estado deve voltar para `Em Andamento` até que tudo seja implementado, compilado e testado.
   - Novas metas (`05`, `06`, etc.) podem ser adicionadas seguindo o mesmo padrão `XX_META_INFO.md` e `XX_META_STATUS.md`, devendo ser registradas em [metas/README.md](metas/README.md) e [docs/README.md](docs/README.md).
6. **Ciclo Contínuo (Concluiu Meta X → Cria/Avança para Meta X+1):**
   - **Nunca** abandone ou pule uma meta pela metade: a meta atual (`X`) precisa estar 100% concluída (implementada, compilada e com todos os testes passando) antes de seguir adiante.
   - Assim que a Meta `X` for concluída, avance imediatamente para a Meta `X + 1`. Se todas as metas listadas em [metas/README.md](metas/README.md) já tiverem sido concluídas, o agente deve **criar automaticamente a próxima meta lógica (`X + 1`)** (`XX_META_INFO.md` e `XX_META_STATUS.md`), registrá-la em [metas/README.md](metas/README.md) e [docs/README.md](docs/README.md) e dar continuidade ao desenvolvimento.

---

## 3. Regras Técnicas Inegociáveis
* **Código 100% Geral/Global (Sem Prefixos de Jogo ou `ynix_`):**
  - **Nunca** coloque prefixos ou nomes específicos de jogos (ex.: `limbo_`, `bloodborne_`, hacks por `TITLE_ID`) no código-fonte, nem prefixos `ynix_` / `YNIX` em namespaces, nomes de arquivos, pastas ou targets do CMake.
  - Todo o código dos módulos (`pkg`, `loader`, `lifter`, `emitter`, `runtime`, `vfs`) deve ser **genérico e global**, funcionando para qualquer título de PS4.
  - Utilize o namespace raiz `ps4` dividido por módulo:
  * `ps4::pkg` (`include/pkg/`, `src/pkg/`)
  * `ps4::loader` (`include/loader/`, `src/loader/`)
  * `ps4::lifter` (`include/lifter/`, `src/lifter/`)
  * `ps4::emitter` (`include/emitter/`, `src/emitter/`)
  * `ps4::runtime` (`include/runtime/`, `src/runtime/`)
* **Modularidade Estrita e Separação de Tipos (`types/`):**
  - Cada responsabilidade deve permanecer isolada em seu módulo e exposta por headers limpos em `include/<modulo>/`.
  - **Nunca** empilhe várias `struct`s/tipos de dados ou múltiplas classes de serviço/lógica no mesmo arquivo. Separe:
    - Tipos/structs em `include/<modulo>/types/<nome_do_tipo>.hpp` (um tipo principal por arquivo).
    - Enums em `include/<modulo>/enums/<nome_do_enum>.hpp` (um `enum`/`enum class` principal por arquivo).
    - Classes de lógica/serviço em `include/<modulo>/<nome_da_classe>.hpp` e `src/<modulo>/<nome_da_classe>.cpp` (**uma classe principal por arquivo**, evitando juntar `Decoder` + `Emitter` ou `Writer` + `Archive` no mesmo arquivo).
* **Documentação e Comentários de Código Sempre em Português (PT-BR):** Toda documentação em `docs/`, `metas/`, `README.md`, `AGENT.md`, bem como **todos os comentários (`//`) e docstrings (`///`) no código-fonte** (`include/`, `src/`, `tests/`), devem ser escritos em **Português do Brasil (PT-BR)**.
* **Testes Obrigatórios:** Nenhuma meta pode ser marcada como concluída sem testes unitários/integração em `tests/` cobrindo as novas funcionalidades e passando no `ctest`.
* **Build Padrão (Windows / MinGW):**
  ```powershell
  cmake -B build -G "MinGW Makefiles" -DCMAKE_CXX_COMPILER=g++
  cmake --build build
  ctest --test-dir build --output-on-failure
  ```

---

## 4. Pesquisa de Referências e Armazenamento Local
* O agente **pode e deve** buscar referências técnicas, códigos de referência (ex.: `shadPS4`, projetos de recompilação estática, especificações do Orbis OS / ELF64 / PKG / GNM), tabelas de NIDs e documentações externas sempre que necessário para implementar uma meta com precisão.
* Quando uma documentação, tabela ou referência encontrada for útil para o projeto, o agente deve **armazená-la localmente** em `docs/references/` (em Markdown ou texto organizado, com a fonte/URL citada) e indexá-la em [docs/references/README.md](docs/references/README.md) para consulta futura.

---

## 5. Referências Rápidas
* [Índice da Documentação](docs/README.md)
* [Referências Externas Salvas](docs/references/README.md)
* [Índice de Metas](metas/README.md)
* [README Principal](README.md)
