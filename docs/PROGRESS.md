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
| Inicializar o runtime Orbis e avançar até a camada gráfica | 15% | Em andamento | O Limbo já percorre o fallthrough de `0x193049` e executa `MOV AL, [RIP+disp32]` em `0x19304B`; a falha atual é um ponteiro de string inválido ao chamar `scec_strlen` por `sub_189720`. |
| Mostrar o primeiro frame por Vulkan/SPIR-V | 20% | Pendente | Ainda não iniciado. |
| Validar áudio e entrada de controle | 10% | Pendente | Ainda não iniciado. |
| Confirmar uma sessão estável com vídeo, áudio e controles | 10% | Pendente | Ainda não iniciado. |

## Estado medido

- O PKG local identifica `UP2054-CUSA01664_00-PLAYDEADD11LIMBO` e contém `entry_keys.bin` e `image_key.bin` cifrados.
- O digest do DK1 derivado da passcode de 32 zeros confere com o slot 1 de `entry_keys.bin`. A CLI aceita EKPFS externa via `--ekpfs <64_hex>`, mas o PFS ainda não monta; zeros como EKPFS bruta não correspondem à chave derivada.
- `cmake --build build --parallel 2` concluiu; `ctest --test-dir build --output-on-failure` passou 6/6 suítes.
- `--pkg-info` lista `/uroot/pfs_image.dat`; a extração/PFSC agora entrega o `eboot.bin` real.
- O teste direcionado de `XOR EDX, 0x20` em `0x19925B` passou. A Meta 263 adicionou backing esparso para o mapeamento direto de 1 GiB; a execução do Limbo avançou além de `0x3FFFFFF0`.
- A cobertura medida do SELF é 98,7277% (594.483/602.144 instruções), com 131/547 NIDs resolvidos. A Meta 269 ampliou a recuperação de funções de 9.787 para 10.366 e decodificou o `MOV AL` do fallthrough.
- A geração atual descobriu 10.366 funções (antes 9.787). O build único `games/build/standalone/Limbo/build/Limbo.exe` concluiu; a execução passou pelo bloco de inicialização anterior e agora falha lendo `0x6365786562696C2F` como string, ao entrar em `scec_strlen`. Ainda não há primeiro frame.

## Critério de 100%

O progresso chega a 100% quando o jogo recompilado mostra o primeiro frame em Vulkan/SPIR-V, reproduz áudio, aceita controles e permanece estável em uma sessão completa. Build e testes verdes do recompilador, por si só, não concluem esses marcos.
