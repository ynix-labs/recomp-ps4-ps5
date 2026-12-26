# Meta 279 — Origem guest dos alvos `Vtable` inválidos

## Objetivo
Registrar o endereço da instrução guest que emite cada aviso de alvo indireto não registrado, para identificar a causa dos alvos `Vtable` inválidos surgidos após semear `0x192D00`.

## Evidência
- A execução atual não repete mais o alvo `JmpReg` `0x192D00`.
- Os novos avisos são `Vtable` para `0xBE388B00268C8305`, `0x0` e `0x1`, sem endereço da instrução de origem.
- A cobertura com o seed `0x192D00` permanece em 98,6614%; CTest está sendo medido nesta iteração.

## Escopo
Adicionar endereço guest de origem à API do logger, passá-lo nos caminhos emitidos de JmpReg/CallReg/JmpRipRelMem/Vtable e cobrir a formatação em teste.

## Critério de conclusão
CTest passa; Limbo regenera e compila; o resumo/runtime mostra o endereço da instrução que gerou cada alvo `Vtable` inválido, permitindo abrir uma meta de correção causal.

## Resultado
Concluída. Os alvos `0xBE388B00268C8305`, `0x0` e `0x1` vêm de `call [rax+0x10]` em `0x192D26`, dentro de `sub_192d00`. O executável compila e roda, mas ainda não chega ao primeiro frame; a análise causal segue na Meta 280.
