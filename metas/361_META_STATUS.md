# Status — Meta 361

## Estado: Concluída (100%)

## Checklist

- [x] Identificar `aPcyptbOiZs#A#B` em `0x6287F0` como `sigprocmask` de libkernel.
- [x] Registrar `aPcyptbOiZs` no `NidResolver`.
- [x] Implementar máscara de sinais por contexto guest e operações POSIX.
- [x] Adicionar testes unitários de máscara, bloqueio de sinais não mascaráveis e ação inválida.
- [x] Rodar CTest (6/6), regenerar/compilar a build canônica (`limbo: 0`) e executar Limbo.
- [x] Confirmar avanço pelo slot `0x6287F0` até `getpagesize` em `0x628820`.
- [x] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Cobertura do SELF: 609.291/611.745 instruções (99,5989%); 10.662 funções.
- Build canônica: código 0; CTest: 6/6.
- Runtime resolveu `sigfillset` e parou em `sigprocmask` no slot `0x6287F0`.
- Ainda sem primeiro frame.

## Validação final

- CTest: 6/6 aprovados; build canônica do Limbo: código 0.
- Após regenerar os stubs, o runtime não registra `aPcyptbOiZs#A#B` como import não resolvido e avança até `k+AXqu2-eBc#A#B` (`getpagesize`) em `0x628820`, Meta 362.
- Ainda sem primeiro frame.
