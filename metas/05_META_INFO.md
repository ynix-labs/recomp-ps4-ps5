# Meta 05 — Info: Empacotamento Criptografado & VFS Nativo

> Índice: [Metas](README.md) | Status: [05_META_STATUS](05_META_STATUS.md) | Docs: [Empacotamento & VFS](../docs/PACKAGING_AND_VFS.md)

## Objetivo
Permitir que o projeto recompilado seja distribuído em uma pasta enxuta contendo `<NomeDoJogo>.exe` e containers `.pak` comprimidos e **criptografados (AEAD 256-bit)** de forma que apenas o autor (via chave/CLI) e o próprio executável consigam descriptografar e ler os dados em RAM via VFS.

## Escopo Planejado
- Especificação do container `.pak` com compressão + criptografia autenticada (**ChaCha20-Poly1305** ou **AES-256-GCM**) cobrindo tabela de índices e blocos de dados.
- Derivação/vinculação da chave de 256 bits no código C++ gerado para o executável (sem arquivos de chave externos).
- Comandos na CLI `ps4recomp` para o autor empacotar/inspecionar/extrair com sua chave (`--pak-pack`, `--pak-unpack`).
- VFS integrado ao `orbis_runtime` (`sceKernelOpen`, `sceKernelRead`, `sceKernelLseek`, `sceKernelClose`) descriptografando e descomprimindo exclusivamente em RAM (*zero disk drop*).
- Testes automatizados validando criptografia, rejeição de chave errada/arquivo adulterado e leitura via VFS.
