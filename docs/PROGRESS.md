# Progresso de execução do Limbo

Objetivo ativo: executar *Limbo* (`CUSA01664`, PS4) nativamente no PC, com vídeo Vulkan/SPIR-V, áudio e controles.

## Progresso geral

**15% — 1 de 7 marcos concluído**

`███░░░░░░░░░░░░░░░` 15%

O percentual representa marcos completos. O marco inicial confirma a identidade e inspeciona as entradas externas do PKG; ele não indica que o jogo já recompilou ou iniciou.

| Marco | Peso | Estado | Evidência |
| --- | ---: | --- | --- |
| Identificar o PKG e inspecionar seus metadados/entradas externas | 15% | Concluído | CUSA01664, LIMBO, v01.00; 25 entradas PKG extraídas. |
| Abrir o PFS e extrair `eboot.bin` e conteúdo do jogo | 15% | Em andamento | A passcode confere com o digest DK1 e o vetor conhecido AES-XTS passa; o parser ainda retorna `PFS Files: 0` e os inodes raiz candidatos são inválidos. |
| Gerar o projeto C++ nativo e compilar o executável | 15% | Pendente | O recompilador informa `eboot.bin not found inside PKG PFS image`. |
| Inicializar o runtime Orbis e avançar até a camada gráfica | 15% | Pendente | Ainda não há executável do jogo. |
| Mostrar o primeiro frame por Vulkan/SPIR-V | 20% | Pendente | Ainda não iniciado. |
| Validar áudio e entrada de controle | 10% | Pendente | Ainda não iniciado. |
| Confirmar uma sessão estável com vídeo, áudio e controles | 10% | Pendente | Ainda não iniciado. |

## Estado medido

- O PKG local identifica `UP2054-CUSA01664_00-PLAYDEADD11LIMBO` e contém `entry_keys.bin` e `image_key.bin` cifrados.
- O digest do DK1 derivado da passcode de 32 zeros confere com o slot 1 de `entry_keys.bin`. A CLI aceita EKPFS externa via `--ekpfs <64_hex>`, mas o PFS ainda não monta; zeros como EKPFS bruta não correspondem à chave derivada.
- `cmake --build build --parallel 2` concluiu; `ctest --test-dir build --output-on-failure` passou 6/6 suítes.
- `--pkg-recomp ... --build-exe` foi tentado novamente, mas para antes da geração do projeto porque não encontra `eboot.bin` no PFS.
- `ps4recomp --coverage games/build/standalone/Limbo` não consegue medir cobertura porque `eboot.bin` ainda não foi extraído.
- Nenhum executável do Limbo foi gerado ou iniciado nesta etapa.

## Critério de 100%

O progresso chega a 100% quando o jogo recompilado mostra o primeiro frame em Vulkan/SPIR-V, reproduz áudio, aceita controles e permanece estável em uma sessão completa. Build e testes verdes do recompilador, por si só, não concluem esses marcos.
