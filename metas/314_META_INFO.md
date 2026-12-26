# Meta 314 — Registrar destinos vtable pendentes em `0x2df2ff`

## Objetivo
Adicionar ao manifesto do Limbo os quatro destinos indiretos que o runtime observou em `0x2df2ff` e que o preflight confirmou como decodificáveis.

## Evidência inicial
- A Meta 313 executou uma build com 11.882 funções, mas o runtime parou em `guest_pc=0x2df2ff`.
- O resumo reportou sete chamadas pendentes e quatro destinos únicos: `0x387070`, `0x2e4a00`, `0x386c40` e `0x386940`.
- O preflight validou respectivamente 2, 343, 2 e 2 instruções; portanto, são candidatos pequenos e objetivos para seeds da geração atual.

## Escopo
Adicionar as quatro entradas ao manifesto `tools/seeds/limbo.txt`, confirmar no teste do manifesto, regenerar e compilar uma única build, rodar CTest, executar Limbo e registrar o próximo gargalo. Atualizar a documentação e publicar a meta.

## Critérios de conclusão
- As quatro seeds aparecem uma única vez no manifesto e são carregadas automaticamente.
- A geração e a compilação terminam com sucesso.
- CTest passa e a execução registra o novo endereço de progresso ou o erro seguinte, sem alegar primeiro frame se ele não ocorrer.
- Cobertura, logs e estado do Limbo ficam documentados; commit publicado no GitHub.
