# Status — Meta 386

## Estado: Concluída (100%)

- [x] Identificar que `sceKernelCreateSema` lia `RDX`/`RCX` como contagem inicial/máxima, apesar de o guest passar `RCX=initCount` e `R8=maxCount`.
- [x] Corrigir a assinatura do HLE e validar semáforo vazio no teste unitário.
- [x] Dar pilha guest independente a cada thread, respeitando `scePthreadAttrSetstacksize`.
- [x] Passar o teste runtime direcionado, compilar a build canônica e medir a próxima falha no Limbo.
- [x] Abrir a Meta 387 para o alvo virtual `0x2F7C0` agora alcançado em `0x2F39B`.

## Medição inicial

- Antes da correção, o HLE criava semáforos com `init=1` apesar do guest pedir `init=0`; os workers passavam direto pela espera enquanto o objeto ainda estava incompleto.
- Após corrigir `sceKernelCreateSema`, os seis workers `0x195820` passam de `0x195A54`.
- A execução então inicia o worker `0x2F390` e falha em `0x2F39B` porque o alvo guest `0x2F7C0` ainda não está registrado.
- CTest runtime direcionado passou; a build canônica compilou. Primeiro frame: não confirmado.
- Primeiro frame: não confirmado.
