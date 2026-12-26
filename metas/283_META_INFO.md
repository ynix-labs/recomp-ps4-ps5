# Meta 283 — Flags de `TEST r32, r32` no bootstrap do Limbo

## Objetivo
Corrigir a geração da flag de sinal (`SF`) para `TEST` com operandos de 32 bits e validar que o bootstrap do Limbo não transforma índices negativos em endereços guest inválidos.

## Evidência
- A hipótese inicial de um campo de sentinela incorreto em `sub_2ed090` não explicou a falha e foi descartada.
- A execução chegou a `0x2E76EB` e tentou escrever em `0xFFFFFFFFFFFFF804`.
- Em `sub_2e7650`, o código lê um índice de 32 bits com valor negativo (`0xFFFFFF80`) e executa `TEST` antes de um salto condicional de sinal.
- O emissor calculava `SF` como `static_cast<int64_t>(res) < 0`. Como `res` vinha zero estendido de 32 bits, o sinal de bit 31 era perdido; o ramo executava uma multiplicação que produzia `-2048`.
- O emissor agora limita o resultado a `uint32_t`, interpreta `SF` como `int32_t` e emite também `CF=0`, `OF=0` e `PF` para `TEST`.

## Escopo
Corrigir `TEST r32, r32` sem alterar a semântica de operandos de 64 bits, adicionar teste de emissão direcionado, executar CTest e regenerar/compilar/executar o Limbo no caminho canônico.

## Critérios de conclusão
- Teste direcionado confirma a largura de 32 bits e o cálculo de `SF`.
- CTest completo passa.
- Executável do Limbo é regenerado e compilado em `games/build/standalone/Limbo/build/Limbo.exe`.
- Runtime ultrapassa `0x2E76EB`; registrar próximo estado e se uma janela/primeiro frame apareceu.
- Documentação consolidada e publicada no GitHub.
