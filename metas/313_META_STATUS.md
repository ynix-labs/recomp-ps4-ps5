# Status — Meta 313

## Estado: Concluída (100%)

## Checklist
- [x] Reproduzir o crash em `0x2486c1` após regeneração apenas com as seeds `0x192d00` e `0x1936d0`.
- [x] Confirmar no log 12 alvos indiretos pendentes, incluindo entradas já validadas em metas anteriores.
- [x] Criar manifesto versionado com seeds validadas e carregá-lo automaticamente no build Limbo.
- [x] Testar manifesto + seeds explícitas repetidas e regenerar/compilar Limbo.
- [x] Rodar CTest, cobertura e execução; registrar o próximo gargalo e atualizar documentação/GitHub.

## Evidência da execução
- Em 28/12/2026, a build com duas seeds incluiu 10.695 funções, mas a execução caiu em `guest_pc=0x2486c1` tentando ler `0xb060c367`. O resumo listou 12 destinos sem registro; alguns são alvos já trabalhados nas Metas 284, 291, 294, 299 e 304.
- Sem manifesto cumulativo, regenerar com a seed mais recente descarta as anteriores e traz de volta falhas já superadas.
- A primeira geração automática incluiu 11.835 funções. O runtime avançou de `0x2486c1` até `0x1a62fd`, ainda com destinos sem registro. O preflight confirmou instruções nos alvos `0x197b30`, `0x197c00`, `0x1b78c0`, `0x3a1e0`, `0x1936f0`, `0x307680`, `0x70080`, `0x1baf20` e `0x1bb19c`; esses destinos foram adicionados ao manifesto.
- O manifesto tem 78 seeds únicas e foi carregado automaticamente; a build canônica terminou com código 0 e gerou 11.882 funções.
- `python -m unittest discover -s tools/tests -v` passou 11/11; `ctest --test-dir build --output-on-failure` passou 6/6 em 45,73 s.
- `run limbo --seconds 15` falhou em `guest_pc=0x2df2ff` depois de registrar 7 destinos vtable sem função; há quatro destinos únicos (`0x387070`, `0x2e4a00`, `0x386c40`, `0x386940`), todos confirmados por preflight. Ainda sem primeiro frame.
- Cobertura base: 10.662 funções, 611.745 instruções, 2.454 desconhecidas, 142 NIDs mapeados e 3 placeholders (145/547 resolvidos; 99,5989%).
