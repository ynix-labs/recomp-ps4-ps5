# Meta 34 — Relatório de Cobertura & Smoke Test E2E com Executável ELF/SELF Real

## Objetivo
Expandir a suíte de validação *end-to-end* e o relatório de cobertura do `X86Lifter` para exercitar um módulo completo com instruções combinadas (prólogo/epílogo, `lea`, `rep stosb`/`rep movsb`, `call`, `jmp [rip+disp32]`, `libc` e `libkernel`), medindo a taxa de instruções decodificadas vs. desconhecidas e garantindo compilação/execução nativa sem falhas.

## Escopo Técnico
1. **Diagnóstico de Cobertura (`X86Lifter::analyze_coverage`):**
   - Garantir contagem precisa de instruções decodificadas vs. `OpKind::Unknown` e listagem de opcodes não suportados para orientar futuras metas.
2. **Teste E2E Ampliado (`tests/test_e2e_pipeline.cpp`):**
   - Gerar ELF/SELF sintético multi-função usando chamadas `libkernel` (`sceKernelOpen`/`sceKernelStat`), `libc` (`scec_malloc`/`scec_memcpy`/`scec_free`), `rep stosb` e thunk `jmp [rip+disp32]`, recompilar via `ps4recomp`, compilar o C++20 gerado e executar verificando o código de saída e saída esperada.
3. **Documentação:**
   - Atualizar `docs/README.md` e `metas/README.md`.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
