# Status — Meta 271

## Estado: Concluída (100%)

## Evidência final
- `PfsImage::extract_all` grava arquivos e diretórios do PFS com validação contra caminhos que escapem do destino.
- `--pkg-extract` reconhece `uroot/pfs_image.dat` PFSC, descompacta o PFS interno e extrai seus arquivos; `--pfs-extract` permite extrair diretamente um PFS já expandido, inclusive com EKPFS derivada de content ID e passcode.
- O teste `pkg_tests` verifica a extração do PFS interno sintético; os testes PFSC existentes cobrem o descompactador.
- O PFS local do Limbo entregou 35 arquivos (163.750.996 bytes); o `data.pak` foi gerado com 159.093.770 bytes.
- O executável recompilado foi compilado com os assets. A execução com `data.pak` ainda reproduz o mesmo `/libexec`; esse erro é o alvo da Meta 272.
- `ctest --test-dir build --output-on-failure`: 6/6 passaram.

## Checklist
- [x] Confirmar que o executável atual não possui `data.pak` e que a extração disponível não contém o PFS interno.
- [x] Medir cobertura do Limbo: 602.144 instruções, 7.661 desconhecidas (98,7277% cobertas), 10.366 funções.
- [x] Implementar extração dos arquivos internos PFSC no fluxo de extração do PKG.
- [x] Adicionar teste de regressão para extração do PFS e passar todas as suítes CTest.
- [x] Gerar os assets locais do Limbo, empacotar `data.pak`, recompilar e executar o Limbo.
- [x] Registrar o erro de startup que permaneceu para a Meta 272.
