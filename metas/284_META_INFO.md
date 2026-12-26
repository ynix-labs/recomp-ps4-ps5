# Meta 284 — Alvos indiretos e import `sceKernelCreateEqueue` no Limbo

## Objetivo
Registrar os alvos indiretos observados após a Meta 283 e resolver a chamada de `sceKernelCreateEqueue` para continuar o bootstrap do Limbo.

## Evidência inicial
- A Meta 283 corrigiu `SF` para `TEST r32, r32`; CTest passou 6/6 e o Limbo avançou além de `0x2E76EB`.
- Uma execução registrou alvos indiretos sem função associada `0x1B7CA0` e `0x2E7B20`; ambos foram adicionados à lista de seeds.
- Na execução seguinte, os alvos indiretos sem registro caíram a zero. O próximo bloqueio foi o import `D0OdFMjp46I#n#l` no endereço `0x511308`.
- O NID `D0OdFMjp46I` corresponde a `sceKernelCreateEqueue`, com assinatura `int sceKernelCreateEqueue(SceKernelEqueue*, const char*)`.
- O resolver PS4 agora mapeia o NID e o handler mínimo cria um handle e grava-o no primeiro argumento. Testes focados e CTest passaram 6/6.
- Com os destinos e `sceKernelCreateEqueue` ativos, a execução chegou ao import `HXzjK9yI30k` em `0x511310`; a telemetria mostrou zero alvos indiretos sem registro.
- O NID `HXzjK9yI30k` corresponde a `sceVideoOutAddFlipEvent`. Foi adicionado um handler de sucesso sem entrega de evento, seguindo o comportamento do stub público conhecido; CTest passou 6/6.
- Depois de adicionar `0x1B7EF0`, o runtime mostrou 13 chamadas vtable sem registro, com destinos únicos `0x362550`, `0x362560`, `0x362570`, `0x362590`, `0x1B7640`, `0x1A3290`, `0x1B74A0` e `0x1BBA70`.
- A execução também revelou o import `i6-sR91Wt-4` em `0x511328`, identificado como `sceVideoOutSetBufferAttribute`.
- Foi adicionado handler PS4 que grava os sete campos de 32 bits do atributo e zera os bytes reservados; teste de layout e CTest passaram 6/6.
- Com o handler, Limbo chamou `sceVideoOutSetBufferAttribute` (HLE=503). Os novos destinos vtable sem registro foram `0x1BEC10`, `0x1B79E0`, `0x1A78C0` e `0x1BBB30`.
- A leitura inválida em `0x362D40` continua após essas chamadas ignoradas; os quatro destinos foram adicionados à geração para separar o efeito.
- A execução seguinte revelou um salto indireto para `0x1BEC78` e destinos vtable `0x1A8D50` e `0x1B9E00`; a leitura em `0x362D40` ainda ocorre depois desses saltos ignorados.
- Depois dos seeds de vtable e do handler de atributo, os avisos anteriores desapareceram e a execução avançou a `source=0x2134AA`, destino `0x2134C1` sem registro.
- Após esse salto ignorado, uma leitura em `0x2257E2` tentou acessar `0xFFFFFFFFFFFFFF92`; adicionar `0x2134C1` antes de atribuir causa à leitura.
- Com `0x2134C1` gerado, o fluxo avançou a outro salto em `source=0x2134E1`, destino `0x21352F`. A mesma leitura em `0x2257E2` acontece depois; `0x21352F` também foi adicionado à lista.
- Com `0x21352F` gerado, surgiu `source=0x21330C`, destino `0x21334C`; a leitura em `0x2257E2` continua depois do salto. `0x21334C` foi adicionado à próxima geração.
- Com `0x21334C` incluído, GDB confirmou que `0x2257E2` deriva de `OR EAX, imm32` (`0D 00 40 92 00`) não decodificado; essa correção foi registrada na Meta 285. A execução posterior revelou novos destinos `0x2E7830` e `0x1BA0C0` antes da leitura em `0x362D40`.
- Após incluir `0x2E7830` e `0x1BA0C0`, a execução manteve a falha em `0x362D40` e revelou destinos `0x2134EF`, `0x213B2C`, `0x1B9E50` e `0x1B9DC0` ainda sem registro. O resumo mostrou HLE=503 e zero syscalls desconhecidas.
- Após incluir esses quatro alvos, a execução ainda encontra `0x362D40` e mostra `0x21330E` e `0x2E79C0` sem registro. O bloco guest `0x362D40` também aparece embutido em `sub_362CF4`, então um breakpoint apenas em `sub_362D40` não captura esse caminho.
- A execução chamou `sceVideoOutAddFlipEvent`, com HLE=502 e zero syscalls desconhecidas. O novo alvo indireto sem registro foi `0x2EA400`, observado em `source=0x1B7D58`.
- Após incluir `0x2EA400`, a execução encontrou uma chamada vtable em `source=0x2EA414`, com `this=0x5CF620`, vtable `0x502AC0` e destino `0x1B7EF0` ainda sem registro.
- A leitura guest em `0x362D40` continua falhando no endereço `5188151480328699952` depois da chamada vtable ignorada; o alvo `0x1B7EF0` foi adicionado para confirmar a sequência.
- A leitura anterior em `0x2486C1` (endereço guest `0xB060C367`) ocorreu antes da inclusão dos dois destinos e precisa ser reavaliada após os handlers de equeue e vídeo.

## Escopo
Validar os destinos indiretos observados e os handlers de equeue/vídeo na build regenerada. Continuar até a camada gráfica, usando novos erros de runtime como evidência.

## Critérios de conclusão
- Os destinos observados são gerados e deixam de aparecer como alvos indiretos sem registro.
- Os handlers de `sceKernelCreateEqueue`, `sceVideoOutAddFlipEvent` e `sceVideoOutSetBufferAttribute` são validados durante a execução real do Limbo.
- O próximo bloqueio é identificado e corrigido com teste reproduzível.
- CTest e execução atualizada do Limbo são registrados; documentação consolidada e publicada no GitHub.
