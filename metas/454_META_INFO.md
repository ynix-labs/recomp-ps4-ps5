# Meta 454 — Diagnosticar os slots da vtable do dispatch `JmpReg` em `0x37992`

## Objetivo

Registrar a tabela de métodos virtuais usada pelo dispatch em `0x37992` para validar vários destinos em uma execução.

## Evidência

- As Metas 449–453 registraram cinco destinos de `JmpReg` em uma sequência de métodos do mesmo objeto.
- Os wrappers de `0x37970` e `0x379A0` leem alvos da vtable apontada pelo objeto global em `0x514F28`; os slots consultados incluem `+0xC0`, `+0x100` e `+0x110`.
- O runtime atual parou em `0x37992`, alvo `0x3A530`; o preflight do alvo reporta caminho incompleto após 25 instruções.

## Critérios

- Emitir um dump dos slots da vtable quando `sub_37970` executar, reutilizando `RuntimeLogger::log_vtable_slots`.
- Adicionar teste que confirma a chamada de diagnóstico no C++ gerado para `JmpReg` em `0x37992`.
- Rodar CTest, atualizar a build canônica, executar Limbo e registrar os destinos encontrados.
