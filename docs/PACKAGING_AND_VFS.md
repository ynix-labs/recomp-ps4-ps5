# Empacotamento Criptografado & VFS Nativo

> Índice: [Documentação](README.md) | Anterior: [Runtime Orbis OS HLE](ORBIS_RUNTIME.md)

Na recompilação nativa para PC, o objetivo **não** é gerar um executável gigante de 5 GB+ nem deixar milhares de arquivos soltos ou legíveis em disco.

## Estrutura da Pasta Final do Jogo
```text
MeuJogo_PC/
├── build/
│   └── MeuJogo.exe    # Código C++20 recompilado + runtime Orbis HLE + chave vinculada
└── data.pak           # Container compactado e criptografado (AEAD)
```

O CLI grava o executável em `build/<Nome>.exe` e mantém o `data.pak` na pasta do projeto. Execute o binário com o diretório de trabalho apontando para a pasta do projeto, para que o VFS encontre o pacote.

## Modelo de Proteção do `.pak`
O container `.pak` só pode ser descriptografado **pelo autor (via CLI/chave mestre)** ou **pelo próprio `MeuJogo.exe`**:

1. **Criptografia Autenticada (AEAD — ChaCha20-Poly1305 ou AES-256-GCM):**
   - Tanto a tabela de índices (nomes e offsets dos arquivos) quanto os blocos de dados comprimidos são criptografados com chave de 256 bits e *nonce* único por bloco/entrada.
   - A tag de autenticação (Poly1305 / GCM) garante que qualquer adulteração no `.pak` seja rejeitada imediatamente.
2. **Chave Vinculada ao Executável (Sem Chave em Texto Claro):**
   - Durante a geração do projeto C++20, o emissor gera uma chave única por build/jogo e a embute de forma protegida/derivada dentro do executável compilado (não em arquivos `.ini` ou `.json` externos).
   - O autor mantém a chave/passphrase para inspecionar ou reempacotar o `.pak` pela CLI (`ps4recomp --pak-unpack` / `--pak-pack`).
3. **Descriptografia Exclusiva em RAM (*Zero Disk Drop*) e Modo Dev:**
   - As chamadas de arquivo do Orbis OS (`sceKernelOpen`, `sceKernelRead`, `sceKernelLseek`, `sceKernelClose`) passam pelo **VFS** (`VfsDevice`).
   - Em distribuição (`mount_pak`), o VFS lê o bloco criptografado de `data.pak`, descriptografa e descomprime **somente em memória RAM** sob demanda (*streaming*).
   - Em desenvolvimento (`mount_directory`), o VFS permite montar uma pasta local `/app0` sem criptografia para agilizar testes iterativos.

---
Relacionado: [Meta 05 Info](../metas/05_META_INFO.md) • [Meta 05 Status](../metas/05_META_STATUS.md)
