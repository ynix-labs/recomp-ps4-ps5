# Meta 393 — Corrigir a divergência do payload shader do Limbo

## Objetivo

Determinar por que o registro 1352 de `limbo_boot.pkgps4` fornece 624 bytes embora os campos internos façam `sub_219BE0` calcular 8.720 bytes, e corrigir a origem do payload para que o parser aceite um shader válido.

## Evidências confirmadas

- Caminho consultado: `derived/ps4/data/shaders/fixedfunction.fxFixedFunction2DUVVS.d`.
- CRC32 case-folded: `0x479D7518`; registro 1352 do pacote de boot.
- Offset lógico do registro: `0x12472CE`; tamanho armazenado: `0x270` (624 bytes).
- Os primeiros 32 bytes do registro coincidem com o buffer de runtime em `0x171E2A0`.
- O guest em `0x219D90` informa `shaderBinarySize 624` e `Program size 8720`.
- Instrumentação no callsite capturou o objeto parseado em `0x2642270`. Seus campos formam ponteiros derivados do buffer em offsets `0xDC8`, `0x19D8` e `0x2178`, todos além dos 624 bytes fornecidos. O tamanho computado `0x2210` corresponde a 8.720 bytes.
- O conteúdo do registro tem tamanho consistente com o índice do pacote; ainda é preciso explicar por que os offsets/contagens serializados descrevem uma região maior do que a entrada.
- O runtime permanece ativo por 10 segundos, mas não registra submit GNM nem flip.

## Critérios

- Identificar a semântica dos campos do payload que levam ao tamanho esperado de 8.720 bytes.
- Confirmar se o asset de 624 bytes é incompleto, compactado, um descritor, ou se o parser recebe os argumentos incorretos.
- Implementar uma correção de causa raiz, sem ignorar a validação de tamanho nem fabricar bytecode.
- Adicionar cobertura para o caso confirmado; passar CTest e a build canônica do Limbo.
- Executar o Limbo e medir submits GNM, flips e erro do parser.
- Atualizar documentação e publicar no GitHub.

## Limite

Não considerar primeiro frame até observar flip real no runtime. O parser aceitar o payload por si só não conclui a meta de execução do jogo.
