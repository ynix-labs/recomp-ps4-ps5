# Status — Meta 365

## Estado: Concluída (100%)

## Checklist

- [x] Registrar `Unresolved JmpReg` em `0x5C8E2B` e o alvo guest `0x5C8E68`.
- [x] Confirmar o alvo no log de runtime e na tabela de destinos gerada.
- [x] Adicionar `0x5C8E68` ao manifesto cumulativo e cobrir o encaminhamento no teste.
- [x] Executar CTest, regenerar/compilar Limbo e medir o runtime.
- [x] Registrar o novo bloqueio e atualizar a documentação; Meta 366 criada antes da publicação.

## Medição inicial

- O manifesto registra `0x5C8E68`; o teste `tools_tests` verifica o encaminhamento cumulativo das seeds.
- CTest passou 6/6. Build canônica do Limbo terminou com código 0.
- Runtime atravessou o salto `0x5C8E2B` para `0x5C8E68`.
- Novo bloqueio: import `f7KBOafysXo#A#B` no slot `0x628790`; Meta 366 investiga o símbolo.
- Ainda sem primeiro frame.
