# Meta 198 — MOV entre registradores e memória relativa a RIP

## Objetivo
Decodificar `MOV r/m, r` e `MOV r, r/m` com endereçamento RIP relativo na inicialização.

## Evidência inicial
- O PS5 ainda falha na inicialização. A sequência de `sub_7abe60` contém `48 89 0D disp32` após os MOV imediatos corrigidos.
- O decoder retorna instrução desconhecida para essa forma. O mesmo código atende PS4 e PS5.
- Coverage inicial de instruções PS4 98,3974% e PS5 96,7433%.

## Critérios
- Decodificar cargas e gravações RIP relativas de 16, 32 e 64 bits.
- Testar endereços, larguras e emissão. Validar testes e builds dos dois jogos.

> Meta criada antes da implementação e do próximo push.
