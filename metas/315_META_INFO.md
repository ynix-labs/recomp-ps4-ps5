# Meta 315 — Rastrear salto virtual pendente antes da escrita em `0x7dbe8`

## Objetivo
Determinar e corrigir a causa do valor inválido usado pela escrita de um byte em `sub_7db20` (`0x7dbe8`), que ocorre depois do salto indireto não resolvido em `sub_73060` (`0x7306b`).

## Evidência inicial
- A Meta 314 permitiu ao Limbo avançar além de `0x2df2ff`; o runtime terminou com escrita em `0x73594ceb` (`guest_pc=0x7dbe8`, 1 byte).
- O C++ gerado em `0x7dbe8` escreve `ctx.regs[3] + sign_extend(ctx.regs[0])`. A instrução anterior chama `sub_73060` em `0x7dbe0` e converte o resultado de volta para 32 bits.
- `sub_73060` carrega um alvo de vtable e executa `jmp rax`; se não acha o alvo no `SyncManager`, só registra `JmpReg` e retorna. Assim, um alvo inválido permanece em `RAX` e pode virar o índice da escrita seguinte.
- O último resumo reportou 14 destinos indiretos sem registro, incluindo valores não plausíveis como endereços de código.

## Escopo
Rastrear em execução o objeto, a vtable, o destino indireto e os registradores em torno de `0x7306b`/`0x7dbe8`; identificar se a causa é estado/vtable corrompido, chamada HLE ausente ou semântica do despachante. Implementar a correção mínima comprovada e teste de regressão.

## Critérios de conclusão
- O caminho que produz a escrita em `0x73594ceb` foi atribuído a uma causa raiz demonstrável.
- A correção evita essa escrita inválida sem mascarar silenciosamente um alvo indireto desconhecido.
- Testes, CTest, build única do Limbo e execução foram medidos; novo progresso ou bloqueio seguinte registrado.
- Documentação e GitHub atualizados com o estado real; sem afirmar primeiro frame antes de observá-lo.
