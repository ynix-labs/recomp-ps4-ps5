# Meta 271 — Extração dos recursos do PFS interno do Limbo

## Objetivo
Permitir extrair os arquivos do PFS interno PFSC do Limbo e empacotá-los no `data.pak` usado pelo executável recompilado.

## Evidência
- `games/build/standalone/Limbo/build/Limbo.exe` não tem `data.pak` ao lado.
- `work/limbo` contém o `pfs_image.dat` externo (PFSC, 146.374.785 bytes) e `pfs_image.raw` (PFS expandido, 166.002.688 bytes), mas `work/limbo/uroot` não tem os recursos internos do jogo.
- A execução sem `data.pak` encerra durante a inicialização com leitura inválida associada à string `/libexec`.
- `--pkg-recomp` já descompacta o PFSC interno para localizar `eboot.bin`, enquanto `--pkg-extract` só extrai a camada PFS externa.

## Escopo
- Reutilizar a leitura do PFS interno para extraí-lo junto dos arquivos do PKG.
- Testar o caminho de extração aninhada e manter a extração do PKG externo funcionando.
- Extrair os recursos locais do Limbo, gerar `data.pak` e recompilar o executável único dentro de `build/`.
- Executar com o pacote montado e registrar o próximo bloqueio real.

## Critério de conclusão
O diretório de assets contém os arquivos do PFS interno, o `data.pak` correspondente é gerado ao lado do projeto, os testes passam e a execução é repetida para identificar o próximo bloqueio.
