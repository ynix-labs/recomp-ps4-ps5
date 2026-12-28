# Meta 393 — Corrigir a divergência do payload shader do Limbo

## Objetivo

Determinar por que o registro 1352 de `limbo_boot.pkgps4` fornece 624 bytes embora os campos internos façam `sub_219BE0` calcular 8.720 bytes, e corrigir a origem do payload para que o parser aceite um shader válido.

## Evidências confirmadas

- Caminho consultado: `derived/ps4/data/shaders/fixedfunction.fxFixedFunction2DUVVS.d`.
- CRC32 case-folded: `0x479D7518`; registro 1352 do pacote de boot.
- Offset lógico do registro: `0x12472CE`; tamanho armazenado: `0x270` (624 bytes).
- Os primeiros 32 bytes do registro coincidem com o buffer de runtime em `0x171E2A0`.
- O guest em `0x219D90` informa `shaderBinarySize 624` e `Program size 8720`.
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
