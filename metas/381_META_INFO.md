# Meta 381 — Registrar o segundo destino virtual da vtable `0x4F0450`

## Objetivo

Registrar o destino `0x2F930` chamado em `guest_pc=0x2B01E` e continuar a inicialização do Limbo.

## Evidência

- Depois da Meta 380, o dispatcher resolve `0x2F8F0`.
- O runtime avança até `guest_pc=0x2B01E`, com `this=0x2802DD0`, vtable `0x4F0450` e destino `0x2F930`.
- A relocação ELF em `0x4F0468` tem addend `0x2F930`.
- O runtime ainda não apresentou um primeiro frame.
- Com `0x2F930` adicionado ao manifesto, a chamada virtual seguinte deixou de falhar. O processo encerrou com RAX=0, 510 HLEs, zero destinos indiretos pendentes e 119 logs; foram emitidos avisos de callbacks de saída não registrados.

## Critérios

- Confirmar o destino da slot e incluí-lo no registro de chamadas indiretas.
- Passar testes, medir cobertura, regenerar e compilar a build canônica uma vez e executar o Limbo.
- Registrar o próximo bloqueio ou confirmar diretamente o primeiro frame; atualizar a documentação.
