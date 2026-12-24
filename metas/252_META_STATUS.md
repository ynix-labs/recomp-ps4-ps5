# Status — Meta 252

## Estado: Concluída (100%)

`LOOP`, `LOOPE`, `LOOPNE` e `JRCXZ` agora são decodificados como desvios com contador e condições corretas. Após a mudança, as instruções da família `LOOP` saíram do top 5 de lacunas tanto no ELF PS4 quanto no PRX PS5.

CTest passou em 6/6. Gatekeeper aprovou cobertura de 98,3665% no PS4 e 96,0313% no PS5. Geração e compilação foram feitas em sequência, PS4 e depois PS5. Ambos os builds passaram.

PS4 ficou ativo por 30 segundos sem exceção. PS5 ainda falha em `MemorySpace::pop64` dentro de `sub_2c46050`, com RSP inválido. A triagem seguinte no PS4 encontrou `lock cmpxchg16b` em `0x93d673`.
