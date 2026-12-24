# Meta 248 — VBROADCASTF128 no início do PS5

- Corrigir o opcode `VBROADCASTF128 ymm, m128` em `0x2fdf88` no PS5, incluindo leitura RIP-relative e cópia dos 128 bits para as duas metades do YMM.
- Validar PS4 e PS5 com CTest, gate de cobertura, geração e compilação.
- Executar ambos e registrar o estado observado para direcionar a meta seguinte.
