# Status — Meta 446

## Estado: Concluída (100%)

- [x] Registrar o endereço e o PC do acesso inválido.
- [x] Confirmar que o runtime chegou a zero destinos indiretos não registrados.
- [x] Capturar RSP/RBP, tamanho mapeado e bytes vivos da instrução.
- [x] Corrigir com teste direcionado e passar CTest 6/6.
- [x] Regerar/compilar a build canônica e executar Limbo.
- [x] Atualizar a documentação e preparar a publicação no GitHub.

## Medição inicial

- Build canônica da Meta 445: código 0. CTest 6/6; testes da ferramenta 11/11.
- Runtime: `guest_pc=0x21BAF1`, leitura de 1 byte em `0x264EA15`, além do fim da memória mapeada `0x2643F88`; `alvos indiretos sem registro=0`.
- Sem submit GNM, flip ou primeiro frame.

## Resultado

- Os bytes vivos eram `0F B6 94 24 55 C2 00 00`; `0xC255` é um deslocamento positivo, não um erro de sign-extension.
- A pilha inicial estava a 4 KB do fim da memória. O emissor agora deixa 64 KB de headroom acima do RSP; o teste E2E confirma que `RSP + 0xC255` permanece mapeado.
- CTest passou 6/6 e os testes da ferramenta passaram 11/11. A build canônica terminou com código 0.
- Limbo passou por `0x21BAF1` e parou no próximo erro: leitura de 4 bytes em `guest_pc=0x21BB25`, endereço `0xFFFF49F9`. O preflight aponta o opcode não suportado `35 FF FF 00 00` em `0x21BB23`, `XOR EAX, imm32`; a Meta 447 implementa esse caso.
- Ainda não há submit GNM, flip ou primeiro frame.
