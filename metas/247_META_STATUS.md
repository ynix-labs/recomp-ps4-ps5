# Status — Meta 247

## Estado: Concluída (100%)

CTest passou em 6/6 testes. Cobertura após as alterações 97,7020% no PS4 e 95,5498% no PS5. A geração e a compilação dos dois executáveis passaram.

Na execução limitada a 30 segundos, o PS4 permaneceu ativo até o limite (código 124), sem falha registrada. O PS5 encerrou com leitura fora da memória mapeada. O rastreamento localizou a falha em `sub_2fdf80`. A inspeção do ELF identificou `VBROADCASTF128 ymm0, [rip+disp32]` em `0x2fdf88`, ainda sem suporte, causando dessincronização do decodificador. Essa lacuna foi registrada para a Meta 248.
