# Progresso de execução do Limbo

Objetivo ativo: executar *Limbo* (`CUSA01664`, PS4) nativamente no PC, com vídeo Vulkan/SPIR-V, áudio e controles.

## Progresso geral

**45% — 3 de 7 marcos concluídos**

`████████░░░░░░░░░░` 45%

O percentual representa marcos completos. O marco inicial confirma a identidade e inspeciona as entradas externas do PKG; ele não indica que o jogo já recompilou ou iniciou.

| Marco | Peso | Estado | Evidência |
| --- | ---: | --- | --- |
| Identificar o PKG e inspecionar seus metadados/entradas externas | 15% | Concluído | CUSA01664, LIMBO, v01.00; 25 entradas PKG extraídas. |
| Abrir o PFS e extrair `eboot.bin` e conteúdo do jogo | 15% | Concluído | PFS externo montado, PFSC interno descompactado e SELF extraído. |
| Gerar o projeto C++ nativo e compilar o executável | 15% | Concluído | Projeto compilado; `Limbo.exe` gerado com 51.679.356 bytes. |
| Inicializar o runtime Orbis e avançar até a camada gráfica | 15% | Em andamento | O Limbo avança além do XOR e falha ao escrever 8 bytes em `0x3FFFFFF0`, dentro de `sub_199180` (`0x199279`), antes de criar janela. |
| Mostrar o primeiro frame por Vulkan/SPIR-V | 20% | Pendente | Ainda não iniciado. |
| Validar áudio e entrada de controle | 10% | Pendente | Ainda não iniciado. |
| Confirmar uma sessão estável com vídeo, áudio e controles | 10% | Pendente | Ainda não iniciado. |

## Estado medido

- O PKG local identifica `UP2054-CUSA01664_00-PLAYDEADD11LIMBO` e contém `entry_keys.bin` e `image_key.bin` cifrados.
- O digest do DK1 derivado da passcode de 32 zeros confere com o slot 1 de `entry_keys.bin`. A CLI aceita EKPFS externa via `--ekpfs <64_hex>`, mas o PFS ainda não monta; zeros como EKPFS bruta não correspondem à chave derivada.
- `cmake --build build --parallel 2` concluiu; `ctest --test-dir build --output-on-failure` passou 6/6 suítes.
- `--pkg-info` lista `/uroot/pfs_image.dat`; a extração/PFSC agora entrega o `eboot.bin` real.
- O teste direcionado do XOR `83 F2 20` (`XOR EDX, 0x20`) em `0x19925B` passou e a build nativa do Limbo foi recompilada. A execução avançou, mas ainda termina antes da janela em `Virtual address exceeds mapped memory size: 1073741808` (`0x3FFFFFF0`); esse é o alvo da Meta 263.
- `ctest --test-dir build --output-on-failure` passou 6/6 suítes. O executável atualizado está em `games/build/standalone/Limbo/build/Limbo.exe`; a cópia antiga no diretório pai foi removida. A execução retorna o acesso inválido acima e ainda não há primeiro frame.

## Critério de 100%

O progresso chega a 100% quando o jogo recompilado mostra o primeiro frame em Vulkan/SPIR-V, reproduz áudio, aceita controles e permanece estável em uma sessão completa. Build e testes verdes do recompilador, por si só, não concluem esses marcos.
