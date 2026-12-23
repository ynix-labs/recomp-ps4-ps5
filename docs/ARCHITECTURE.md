# Arquitetura Modular

> Índice: [Documentação](README.md) | Próximo: [Formato PKG & SFO](PKG_AND_SFO.md)

O projeto foi desenhado em camadas independentes sob o namespace raiz `ps4`, evitando acoplamento e facilitando testes isolados por módulo.

```mermaid
flowchart LR
    PKG["pkg (PkgArchive / SfoDocument)"] --> LDR["loader (BinaryLoader / NidResolver)"]
    LDR --> LFT["lifter (X86Lifter / CFG)"]
    LFT --> EMT["emitter (CppEmitter)"]
    EMT --> OUT["Projeto C++20 Nativo"]
    RT["runtime (CpuContext / MemorySpace / Orbis HLE)"] --> OUT
```

## Módulos e Responsabilidades

1. **`pkg` (`ps4::pkg`)**: Leitura nativa de pacotes `.pkg` (CNT), extração de entradas e parsing de `param.sfo`. Veja [Formato PKG & SFO](PKG_AND_SFO.md).
2. **`loader` (`ps4::loader`)**: Parsing de cabeçalhos ELF64 / PS4 SELF (incluindo descompactação Deflate/Zlib via `ZlibInflate`), carregamento de segmentos virtuais, realocações dinâmicas e resolução de NIDs do Orbis OS. Veja [Runtime Orbis OS HLE](ORBIS_RUNTIME.md).
3. **`lifter` (`ps4::lifter`)**: Decodificação x86-64 (System V AMD64 ABI) e descoberta de funções alcançáveis. Veja [Lifter x86-64 & Emissor C++](LIFTER_AND_EMITTER.md).
4. **`emitter` (`ps4::emitter`)**: Geração de código C++20 legível e `CMakeLists.txt` pronto para compilação. Veja [Lifter x86-64 & Emissor C++](LIFTER_AND_EMITTER.md).
5. **`runtime` (`ps4::runtime`)**: Simulação de registradores, memória virtual e stubs HLE das bibliotecas da Sony. Veja [Runtime Orbis OS HLE](ORBIS_RUNTIME.md).
6. **`cli` (`ps4recomp`)**: Interface de linha de comando integrando inspeção, extração e recompilação.

---
Relacionado: [Meta 01](../metas/01_META_INFO.md) • [Meta 02](../metas/02_META_INFO.md)
