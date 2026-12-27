# Status — Meta 366

## Estado: Em andamento

## Checklist

- [ ] Identificar módulo e biblioteca do slot `0x628790`.
- [ ] Resolver `f7KBOafysXo` para símbolo conhecido e confirmar semântica.
- [ ] Corrigir o NID resolver, a ligação estática ou a implementação HLE conforme a evidência.
- [ ] Adicionar/atualizar teste e executar CTest.
- [ ] Regenerar/compilar a build canônica do Limbo e executar o runtime.
- [ ] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Meta 365: CTest 6/6; build canônica terminou com código 0.
- Runtime passou `Unresolved JmpReg` em `0x5C8E2B`, destino `0x5C8E68`.
- Novo bloqueio: `Unresolved import f7KBOafysXo#A#B` no slot `0x628790`.
- Ainda sem primeiro frame.
