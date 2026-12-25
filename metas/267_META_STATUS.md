# Status — Meta 267

## Estado: Concluída (100%)

## Evidência inicial
- Depois da Meta 266, o Limbo não para mais nos imports `_Winit` ou `std::ios_base::Init`.
- A execução agora falha lendo `0x6365786562696C3F`; o backtrace aponta para `sub_193020`.
- Os bytes do SELF em `0x19303C` são `48 03 05 9D DA 37 00` (`ADD RAX, qword ptr [RIP+disp32]`). O gerado contém bytes desconhecidos em `0x19303C` e `0x19303D`, desalinhando a instrução seguinte.

## Checklist
- [x] Decodificar e emitir `ADD r64, [RIP+disp32]`.
- [x] Adicionar teste direcionado do alvo RIP e do código emitido.
- [x] Compilar e passar `ctest --test-dir build --output-on-failure` (6/6).
- [x] Regenerar/recompilar e executar o Limbo; a instrução ADD passou e a falha seguinte apontou para `MOV RAX, FS:[0]`, registrada na Meta 268.

O escopo da meta, a instrução `ADD` em `0x19303C`, foi resolvido. A execução ainda não chega ao primeiro frame; a falha restante é tratada separadamente na Meta 268.
