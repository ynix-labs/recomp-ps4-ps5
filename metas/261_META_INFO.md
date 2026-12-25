# Meta 261 — Diagnóstico da descriptografia XTS do PFS real do Limbo

## Objetivo
Validar e corrigir o caminho AES-128-XTS/PFS que impede a montagem do PFS externo do Limbo, usando a passcode confirmada pelo digest do slot 1 de `entry_keys.bin`.

## Escopo técnico
- Adicionar um teste XTS conhecido (known-answer) independente de encrypt/decrypt round-trip.
- Verificar derivação de chaves, numeração de setores e decodificação do superbloco/dinode assinado usados pelo PFS real.
- Fazer a menor correção comprovada pelo teste e medir de novo `--pkg-info`, extração e `--coverage` no Limbo.

## Critério de conclusão
O teste independente AES-XTS passa, o PKG real monta o PFS e lista `pfs_image.dat` (ou a falha restante é isolada por diagnóstico preciso), e build/`ctest` passam.
