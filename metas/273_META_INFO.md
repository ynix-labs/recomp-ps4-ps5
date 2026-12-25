# Meta 273 — Inicialização de memória direta do Limbo

## Objetivo
Rastrear e corrigir o bloqueio de memória direta que impede o bootstrap do Limbo de avançar até a primeira janela.

## Evidência inicial
- O Limbo foi executado com `data.pak` ao lado do executável.
- O runtime sem depurador ainda termina com leitura inválida do literal `/libexec`.
- A captura GDB confirmou o mapeamento esparso `[0, 0x40000000)` e observou uma escrita de 8 bytes em `0x3FFFFFF0` dentro de `sub_199180`; depois, ocorreu um throw ainda nessa função. Essa escrita cabe no intervalo mapeado. A próxima análise deve capturar o endereço exato que falha antes de ajustar o HLE ou o lifter.

## Escopo
- Medir o estado PS4 do Limbo e localizar as instruções e parâmetros exatos no primeiro acesso inválido.
- Corrigir apenas a causa comprovada no bootstrap de memória direta.
- Adicionar regressão, rodar CTest, regenerar e compilar o Limbo, então executar novamente.
- Atualizar o progresso e versionar a meta com o código validado.

## Critério de conclusão
O acesso inválido identificado deixa de ocorrer, os testes passam e a execução do Limbo avança além do ponto atual. O primeiro frame permanece como objetivo global.

## Resultado
O `MOV` de `0x184E01` usava o endereço `[R15+8]`, mas o lifter ignorava `REX.B` e emitia `[RDI+8]`. Isso apagava quatro bytes de `Config`, deixava o vetor de componentes vazio e levava `sub_189720` a tratar os bytes do literal `/libexec` como ponteiro. A extensão REX.B foi preservada; o teste unitário, 6/6 CTest e o build do Limbo passaram. A execução avançou até o import não resolvido `_Znam` (`hdm0YfMa7TQ#o#n`), acompanhado na Meta 274.
