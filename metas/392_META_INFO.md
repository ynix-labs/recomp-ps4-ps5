# Meta 392 — Identificar o registro de shader carregado pelo Limbo

## Objetivo

Mapear o buffer recebido por `sub_219BE0` até o registro de asset que o carregador retornou. A investigação terminou ao identificar o registro 1352 de `limbo_boot.pkgps4`; a divergência interna do payload segue na Meta 393.

## Evidência inicial

- A Meta 391 localizou o diagnóstico em `guest_pc=0x219D90`, no parser `sub_219BE0`.
- O chamador em `0x1B8F89` passa o ponteiro armazenado em `[rbp-208]` e o comprimento de `[rbp-200]`.
- O comprimento observado é `0x270` (624). O parser lê o tamanho declarado no cabeçalho e calcula `header + 64 = 0x2210` (8.720).
- O carregamento que preenche esses campos ocorre antes, por `sub_18CD70`, chamado em `0x1B8F52`.
- O runtime agora captura os registradores/slots locais do parser e os slots `[rbp-208]`/`[rbp-200]` do frame chamador no momento do erro; a próxima execução fornecerá os valores correlacionados.
- A captura correlacionou o buffer em `0x171E2A0` ao comprimento `0x270`; o frame chamador preserva referências a `0x171DB50`. Os primeiros 32 bytes do buffer não identificam por si só o asset. O diagnóstico seguinte inclui também o cabeçalho do objeto referenciado pelo chamador.
- No objeto `0x171DB50`, os primeiros campos observados são ponteiros `0x502D10` e `0x171DA70`, seguidos pelo valor de 32 bits `0x3949A6C5` em `+0x10`; a semântica desse campo ainda não foi confirmada.
- O caminho do owner é `derived/ps4/data/shaders/fixedfunction.fxFixedFunction2DUVVS.d`. Seu CRC32 case-folded é `0x479D7518`, igual ao hash da entrada 1352 em `limbo_boot.pkgps4`.
- A entrada 1352 tem offset lógico `0x12472CE` e tamanho `0x270` (624 bytes). Seus primeiros 32 bytes são idênticos aos registrados pelo runtime em `0x171E2A0`; o SHA-256 extraído do pacote é `83c6e8596a218e7fb9ad6f37314c368f569a56880304a342186df522ec621539`.
- A origem do buffer está confirmada. O payload do próprio registro tem 624 bytes, enquanto o parser calcula um Program de 8.720 bytes; a Meta 393 investiga e corrige essa divergência.

## Critérios

- Registrar estado suficiente do parser para identificar o ponteiro e os campos do buffer sem despejar o asset inteiro.
- Relacionar o buffer ao objeto/registro fornecido pelo carregador em `sub_18CD70`.
- Confirmar identidade usando o hash do caminho, tamanho, offset e conteúdo do pacote.

## Limite de sucesso

Esta meta não declara primeiro frame. O frame só será confirmado por evidência de flip apresentada pelo runtime.
