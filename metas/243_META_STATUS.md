# Status — Meta 243

## Concluída (100%)

- PS4 passou a inicializar mutexes estáticos na primeira utilização. O erro de canário agora é fatal e explícito.
- PS5 passou a registrar os construtores referenciados pela rotina DT_INIT. O acesso anterior a 0xCCCCCCCCCCCCCC10 deixou de ocorrer.
- CTest 6/6 e builds de ambos os jogos concluídos.
- Cobertura PS4 98,7863%, PS5 96,4810%.
- Novas falhas na execução real: PS4 leitura 0x47DE20BB em sub_ACD620, PS5 leitura -8 em sub_10 durante a inicialização. Os jogos ainda não iniciam de forma estável.
