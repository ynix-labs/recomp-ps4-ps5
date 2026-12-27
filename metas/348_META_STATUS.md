# Status — Meta 348

## Estado: Em andamento

## Checklist
- [x] Confirmar que `sub_31880` lê zero do global guest `0x516e28` antes da chamada virtual.
- [x] Confirmar que a leitura em `0x0` fornece os bytes `"/libexec"`, causando alvo inválido no slot de vtable `+0x60`.
- [x] Localizar o caminho de inicialização: `sub_289d0` aloca o objeto, chama `sub_46d60` e só grava `0x516e28` em `0x28a17`, depois do retorno do construtor.
- [x] Confirmar por captura de pilha que o construtor reentra em `sub_31880` na mesma thread antes dessa gravação; confirmar que `DT_INIT=0x20` está chamado pelo entry point.
- [ ] Corrigir a causa mínima e adicionar teste direcionado quando aplicável.
- [x] Rodar build, CTest e cobertura; registrar que a execução ainda não chega ao primeiro frame.
- [ ] Reexecutar Limbo após a correção, atualizar documentação e publicar no GitHub.

## Medições

- Build raiz: concluída.
- Build canônica `games/build/standalone/Limbo/build/Limbo.exe`: concluída.
- CTest: 6/6 aprovado.
- Cobertura do SELF Limbo: 609.291/611.745 instruções (99,5989%); 145/547 imports mapeados; 10.662 funções descobertas.
- Manifesto do Limbo: seeds dinâmicas `0x47d50` (vtable em `0x318c5`) e `0x47a40` (vtable em `0x2b01e`), observadas nas execuções de diagnóstico.
- Runtime canônico, sem alterações experimentais: chega a `sceVideoOutOpen` e `sceVideoOutAddFlipEvent`, depois falha em `guest_pc=0x318c5` ao ler através do ponteiro guest inválido; nenhum primeiro frame.
- Experimento local não persistido: publicar `0x516e28` antes do construtor avança para uma espera em `sub_47210`, onde `0x515260` está nulo. Publicar ambos com o mesmo objeto chega ao destino `0x47a40`, mas o processo encerra sem frame. Essas escritas não foram mantidas como correção.
- O CLI `--inspect` agora mostra `DT_INIT`; no SELF do Limbo, o valor é `0x20`. Isso elimina a hipótese de que o entry point deixe de executar `DT_INIT`, mas não explica a reentrada.
- Aviso paralelo: shaderBinarySize 624 versus Program size 8720.
