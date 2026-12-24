# Status — Meta 253

## Estado: Em andamento

O PS4 tem uma lacuna reproduzível em `LOCK CMPXCHG16B [r8]` na instrução de endereço `0x93d673`.

O PS5 continua encerrando durante `sub_2c46050` ao ler da pilha o endereço inválido `0xCCCCCCCCCCCCCCCC`. O stack trace passa por `MemorySpace::pop64` e pela inicialização do PRX.
