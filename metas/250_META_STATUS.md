# Status — Meta 250

## Estado: Concluída (100%)

`JRCXZ rel8` e `VPEXTRB` para registrador e memória RIP-relative foram implementados no lifter e emissor, com testes de decodificação e saída gerada.

O gatekeeper aprovou cobertura de 98,1897% no PS4 e 96,2225% no PS5. CTest passou em 6/6 testes. Geração e compilação dos dois executáveis passaram.

Na execução limitada a 30 segundos, PS4 permaneceu ativo até o limite (código 124). PS5 ainda encerrou com leitura inválida em `sub_2c46050`, no `pop64` durante o startup do PRX. A nova cobertura não alterou esse caminho. A próxima triagem aponta `BEXTR` como lacuna frequente do PS4, com 254 ocorrências.
