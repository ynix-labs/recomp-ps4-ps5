# Status — Meta 251

## Estado: Em andamento

No PS4, o scanner sem build aponta 254 ocorrências desconhecidas do grupo `VEX.02.00.F7`, disassemblado como `BEXTR`.

No PS5, a falha persiste em `MemorySpace::pop64` dentro de `sub_2c46050`, acionada no startup do PRX ligado. O endereço inválido corresponde a `0xCCCCCCCCCCCCCCCC`, sinal de estado de stack corrompido ou inválido.
