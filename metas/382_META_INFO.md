# Meta 382 — Localizar o encerramento do Limbo antes do primeiro frame

## Objetivo

Registrar o último `guest_pc` na saída normal e os endereços de callbacks guest de saída não registrados para identificar por que o processo encerra antes de apresentar o primeiro frame.

## Evidência

- Depois de registrar `0x2F930`, o Limbo encerra com RAX=0 e zero destinos indiretos pendentes.
- A inicialização chama `sceVideoOutOpen`, `sceVideoOutSetBufferAttribute` e `sceVideoOutAddFlipEvent`, mas não há primeiro frame confirmado.
- O resumo contém 119 logs, incluindo vários avisos `Callback guest não registrado`, sem informar endereços.
- O stderr contém `shaderBinarySize 624 is not equal to Program size 8720`; a relação com o encerramento ainda não foi comprovada.

## Critérios

- Incluir o último guest PC no resumo de saída e o endereço de cada callback não registrado.
- Adicionar testes de emissão/log, passar CTest, regenerar e compilar a build canônica uma vez e executar o Limbo.
- Usar os endereços observados para decidir a correção seguinte; não declarar frame sem evidência direta.
