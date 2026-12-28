# Meta 392 — Identificar o registro de shader carregado pelo Limbo

## Objetivo

Mapear o buffer de shader recebido por `sub_219BE0` até o registro ou asset que o carregador retornou, para explicar por que o comprimento recebido é 624 bytes enquanto o cabeçalho exige 8.720.

## Evidência inicial

- A Meta 391 localizou o diagnóstico em `guest_pc=0x219D90`, no parser `sub_219BE0`.
- O chamador em `0x1B8F89` passa o ponteiro armazenado em `[rbp-208]` e o comprimento de `[rbp-200]`.
- O comprimento observado é `0x270` (624). O parser lê o tamanho declarado no cabeçalho e calcula `header + 64 = 0x2210` (8.720).
- O carregamento que preenche esses campos ocorre antes, por `sub_18CD70`, chamado em `0x1B8F52`.
- O runtime agora captura os registradores/slots locais do parser e os slots `[rbp-208]`/`[rbp-200]` do frame chamador no momento do erro; a próxima execução fornecerá os valores correlacionados.
- A captura correlacionou o buffer em `0x171E2A0` ao comprimento `0x270`; o frame chamador preserva referências a `0x171DB50`. Os primeiros 32 bytes do buffer não identificam por si só o asset. O diagnóstico seguinte inclui também o cabeçalho do objeto referenciado pelo chamador.
- No objeto `0x171DB50`, os primeiros campos observados são ponteiros `0x502D10` e `0x171DA70`, seguidos pelo valor de 32 bits `0x3949A6C5` em `+0x10`; a semântica desse campo ainda não foi confirmada.
- A causa ainda pode estar no registro selecionado, no asset ou no comprimento produzido pelo carregador; a evidência atual não permite escolher entre essas possibilidades.

## Critérios

- Registrar estado suficiente do parser para identificar o ponteiro e os campos do buffer sem despejar o asset inteiro.
- Relacionar esse buffer ao objeto/registro fornecido pelo carregador em `sub_18CD70`.
- Corrigir somente a incompatibilidade comprovada e adicionar cobertura de teste adequada.
- Passar CTest e a build canônica do Limbo; executar por 30 segundos e medir GNM submits e flips.

## Limite de sucesso

Esta meta não declara primeiro frame. O frame só será confirmado por evidência de flip apresentada pelo runtime.
