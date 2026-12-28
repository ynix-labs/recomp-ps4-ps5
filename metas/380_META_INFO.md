# Meta 380 — Registrar o destino virtual `0x2F8F0` do Limbo

## Objetivo

Resolver a chamada virtual não registrada em `guest_pc=0x2AF7C` para permitir que a inicialização do Limbo continue.

## Evidência

- Depois da Meta 379, o runtime passa da reentrada em `sub_47210` e do objeto nulo em `0x515260`.
- A execução para em `0x2AF7C`, com `this=0x2802DD0` e vtable `0x4F0450`.
- A relocação ELF em `0x4F0460` aponta a entrada chamada para `0x2F8F0`.
- O logger encerra com `alvos indiretos sem registro=1`; ainda não há primeiro frame confirmado.

## Critérios

- Determinar se `0x2F8F0` é uma entrada de função válida e incluí-la no registro de alvos indiretos.
- Passar testes, medir a cobertura, regenerar e compilar a build canônica uma vez e executar o Limbo.
- Registrar o próximo bloqueio ou confirmar diretamente o primeiro frame; atualizar a documentação.
