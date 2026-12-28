# Meta 414 — Decodificar `SHR AL, 1` (`D0 E8`) em `0x23D795`

## Objetivo

Corrigir o decoder do grupo de deslocamentos de byte para aceitar `D0 E8` como `SHR AL, 1`, eliminando a falsa decodificação de `0xE8` como chamada relativa no caminho atual do Limbo.

## Evidências

- Após a Meta 413, o runtime passou a informar `alvos indiretos sem registro=0` e alcançou a função `sub_23d790`.
- O C++ gerado registra `unhandled opcode` em `0x23D795` e interpreta o byte seguinte como `call`, lançando `Unresolved call 0xFFFFFFFF8442E75E` em `0x23D796`.
- O preflight do ELF em `0x23D790` mostra os bytes `D0 E8 C3 ...`; `D0 E8` codifica `SHR AL, 1` e `C3` é `RET`.
- A cobertura geral segue em 99,6024% (10.662 funções, 611.704 instruções, 2.432 desconhecidas); este opcode específico é alcançado no startup e precisa ser corrigido antes de adicionar outro destino.

## Critérios

- Adicionar suporte de decode e emissão para `D0 E8` no teste unitário e no caminho do Limbo.
- Confirmar que o preflight em `0x23D790` não trata `0xE8` como uma chamada.
- Compilar o recompilador, passar CTest, regenerar e compilar a build canônica, e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- Atualizar docs, concluir a Meta 413 e publicar no GitHub.

## Limite

Corrigir este opcode não comprova primeiro frame. É necessário observar submit, draw e flip reais.
