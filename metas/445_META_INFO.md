# Meta 445 — Expor todos os slots legíveis da vtable do Limbo

## Objetivo

Ampliar o diagnóstico runtime para listar até 65 slots não nulos da vtable `0x503090`, mantendo os dados em uma linha e permitindo selecionar o próximo lote inteiro de destinos observados.

## Evidência

- A Meta 444 compilou o diagnóstico e avançou até `0x1A45AB → 0x1BCED0`, slot `+0x80`.
- A primeira versão listava só 16 slots e terminava em `+0x78`, apesar de a execução já alcançar `+0x80`.
- Os slots posteriores ainda não foram medidos em uma única execução.

## Critérios

- O logger deve percorrer até `+0x200`, parar com segurança ao sair da memória legível e limitar a 65 entradas.
- Testes devem comprovar que slots além do 16º aparecem no diagnóstico.
- Adicionar ao manifesto os destinos novos confirmados pelo runtime e pelo preflight.
- Rodar testes, build canônica e Limbo; atualizar documentação e publicar no GitHub.

## Resultado

O diagnóstico listou 54 slots não nulos até `+0x200`; 29 destinos adicionais foram validados e semeados. A build canônica terminou com código 0, CTest 6/6 e testes da ferramenta 11/11. Limbo passou por `0x1BCED0`, chegou a `0x1BCFC0`, e então parou em uma leitura fora da memória em `guest_pc=0x21BAF1`. Ainda sem submit, flip ou frame.
