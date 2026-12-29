# Status — Meta 427

## Estado: Concluída (100%)

- [x] Confirmar o fluxo incorreto no C++ gerado em `0x216465–0x21646A`.
- [x] Gerar `goto` explícito para o fallthrough de call quando houver sequência linear sobreposta.
- [x] Adicionar teste de regressão da emissão.
- [x] Passar CTest, regenerar/compilar a build canônica e executar o Limbo.
- [x] Atualizar docs e publicar o resultado no GitHub.

## Medição inicial

- CTest anterior da base passou 6/6; teste de ferramentas da Meta 426 passou 11/11.
- O runtime da build recém-gerada chegou a `guest_pc=0x216469` e falhou ao ler `0xFFFFFFFFC2E8EE0D`.
- A causa visível no projeto gerado é a continuação linear após call em `0x216465`, embora o retorno do call esteja corretamente registrado como `0x21646A`.

## Validação final

- O emissor agora cria label e `goto` para `address + length` quando o fallthrough de call existe, mas a próxima entrada linear é sobreposta.
- O teste direcionado reproduz `call 0x216465`, uma entrada sobreposta em `0x216466` e continuação em `0x21646A`; valida que o `goto loc_21646a` vem antes do bloco sobreposto.
- `cmake --build build -j3` e CTest passaram; 6/6 suítes verdes.
- A build canônica do Limbo recompilou e linkou com sucesso. O runtime passou por `0x216469` e parou no próximo alvo: `JmpReg` em `0x2164C7 → 0x2164EC`.
- Ainda sem submit GNM, flip ou primeiro frame.
