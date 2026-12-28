# Meta 411 — Resolver `sceCommonDialogInitialize` no startup do Limbo

## Objetivo

Resolver o import ativo no slot `0x511170` (`uoUpLGNkygk#W#W`), identificado pelo NID `uoUpLGNkygk` como `sceCommonDialogInitialize`, e permitir que o startup prossiga pelo HLE correspondente.

## Evidências

- A Meta 410 passou a chamada vtable em `0x196A82`; o runtime agora informa `alvos indiretos sem registro=0`.
- A execução para em `Unresolved import uoUpLGNkygk#W#W at 0x511170`, com processo retornando código 124.
- O ELF registra um único import pendente com NID `uoUpLGNkygk`; a tabela pública de símbolos PS4 identifica esse NID como `sceCommonDialogInitialize`, da `libSceCommonDialog`.
- Referência de NID: [catálogo de bibliotecas PS4](https://github.com/HayatoG/ps4_core/blob/main/docs/LIBRARIES.md).
- O `NidResolver` e o HLE ainda não registram `sceCommonDialogInitialize`.

## Critérios

- Registrar o NID `uoUpLGNkygk` e o handler de `sceCommonDialogInitialize` no perfil PS4.
- Implementar o comportamento de inicialização compatível com os HLE de diálogo já existentes e adicionar testes para resolver o NID e executar o handler.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o jogo para medir o próximo bloqueio e os eventos gráficos.
- Atualizar docs, concluir a Meta 410 e publicar os arquivos da Meta 411 no GitHub.

## Limite

Resolver este import não comprova primeiro frame. A validação exige observar submissão gráfica e flip reais.
