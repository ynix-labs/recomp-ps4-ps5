# Empacotamento Compactado & VFS Nativo

> Índice: [Documentação](README.md) | Anterior: [Runtime Orbis OS HLE](ORBIS_RUNTIME.md)

Na recompilação nativa para PC, o objetivo **não** é gerar um executável gigante de 5 GB+ nem deixar milhares de arquivos soltos do PS4 em disco.

## Estrutura da Pasta Final do Jogo
```text
MeuJogo_PC/
├── MeuJogo.exe        # Código C++20 recompilado + runtime Orbis HLE enxuto
└── data.pak           # Container compactado e protegido (lido apenas pelo .exe)
```

## Como Funciona
1. **Separação Código vs. Assets:**
   - O `MeuJogo.exe` contém apenas o código nativo recompilado (alguns megabytes).
   - Texturas, áudios, modelos e dados de fase extraídos do `.pkg` são empacotados e comprimidos em um ou mais containers `.pak` com cabeçalho próprio, índice comprimido e chave/ofuscação vinculada ao executável.
2. **Sistema de Arquivos Virtual (VFS) no Runtime:**
   - As chamadas de arquivo do Orbis OS (`sceKernelOpen`, `sceKernelRead`, `sceKernelLseek`, etc.) são interceptadas pelo `runtime`.
   - Quando o jogo tenta abrir `/app0/data/texture.gnf`, o VFS lê e descomprime o trecho correspondente diretamente de `data.pak` sob demanda (*streaming*), sem precisar extrair gigabytes no disco do usuário.

---
Relacionado: [Meta 05 Info](../metas/05_META_INFO.md) • [Meta 05 Status](../metas/05_META_STATUS.md)
