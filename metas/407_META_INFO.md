# Meta 407 — Registrar o destino guest `0x1B919E` do salto em `0x1B919C`

## Objetivo

Validar o destino `0x1B919E` observado no `JmpReg` em `0x1B919C` e verificar a relação dele com a jump table em `0x1B93A4`.

## Evidências iniciais

- O runtime da Meta 406 parou em `Unresolved JmpReg at 0x1B919C`, destino guest `0x1B919E`.
- O destino é dois bytes depois do endereço do salto indireto.
- O preflight iniciado em `0x1B919E` percorre código até `0x1B93A4`, onde reporta 48 instruções desconhecidas e bytes de dados da jump table.
- Uma execução anterior do Limbo com o mesmo manifesto alcançou `0x1BB63E`, indicando execução concorrente ou caminhos de inicialização distintos.
- Ainda sem submit GNM nem flip.

## Critérios

- Examinar a entrada da jump table que resulta em `0x1B919E` e confirmar o alvo guest no SELF.
- Adicionar `0x1B919E` ao manifesto e teste se o endereço for um bloco de código válido.
- Regenerar e compilar a build canônica, passar CTest e repetir o runtime.
- Distinguir se o bloqueio anterior reaparece ou se o processo avança a outro evento.
- Atualizar documentação e publicar no GitHub.

## Limite

Registrar o salto não comprova primeiro frame; é necessário observar um flip real.
