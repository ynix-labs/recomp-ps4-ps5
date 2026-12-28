# Meta 396 — Registrar o destino indireto `0x1B920F` do Limbo

## Objetivo

Registrar o destino guest `0x1B920F` observado no salto indireto `JmpReg` em `0x1B919C`, para o Limbo avançar além do parser do shader já corrigido.

## Evidências iniciais

- A build canônica passou e a execução de 30 segundos não repetiu o erro de tamanho do shader.
- O runtime encerrou o caminho com `Unresolved JmpReg at 0x1B919C` e registrou `guest=0x1B920F`.
- O runtime reportou um alvo indireto sem registro, zero syscalls desconhecidas, zero submits GNM e zero flips.
- `0x1B920F` cai em código do ELF; o `preflight` decodifica 48 instruções até encontrar a tabela em `0x1B93A4`.

## Critérios

- Confirmar o destino `0x1B920F` na saída recompilada e no ELF.
- Adicionar o destino ao manifesto cumulativo de seeds do Limbo e ao teste de encaminhamento correspondente.
- Regenerar e compilar a build canônica, passar CTest e executar o Limbo.
- Registrar o próximo gargalo real ou a evidência de submissão/flip.
- Manter a saída do Limbo concentrada na build canônica `games/build/standalone/Limbo/build` e remover artefatos gerados fora da lista CMake ativa.
- Atualizar documentação e publicar no GitHub.

## Limite

Registrar o destino só conclui esta meta. Primeiro frame requer um flip real observado.
