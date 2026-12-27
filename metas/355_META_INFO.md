# Meta 355 — Registrar o destino indireto `0x574AA0`

## Objetivo

Registrar o destino guest `0x574AA0` observado no salto indireto em `0x5745A7` durante a inicialização do Limbo.

## Evidência

- A execução canônica mais recente terminou com `Unresolved JmpReg at 0x5745A7`, alvo `0x574AA0`, `HLE=0`.
- O dispatcher gerado contém a slot `0x628A78 -> 0x574AA0`.
- O endereço é compatível com código da `libc.prx` vinculada: o PRX tem segmento executável e a análise de preflight do offset correspondente decodifica instruções.

## Escopo

Adicionar o alvo ao manifesto cumulativo do Limbo, validar o encaminhamento por teste, executar CTest, regenerar e compilar a build canônica e medir o próximo runtime.

## Critérios de conclusão

- A seed `0x574AA0` é encaminhada ao gerador e registrada no C++ gerado.
- CTest e build canônica passam.
- A execução deixa de parar nesse salto ou apresenta um novo bloqueio explícito.
- Não declarar primeiro frame sem evidência direta.
