# Status — Meta 167

## Estado: Concluída (100%)

## Checklist
- [x] Corrigir truncamento de CFG que deixa labels de branch ausentes, com despacho de alvos fora da função e limite de geração controlado.
- [x] Implementar leitura 32-bit requerida no código C++ emitido.
- [x] Adicionar regressão para branch além do limite antigo e compilar o projeto C++20 gerado para PPSA21703.
- [x] `cmake --build build -j 4` e `ctest --test-dir build --output-on-failure`: 5/5 suítes passaram.
- [x] Build nativo de PPSA21703: sucesso, zero erros; 20.480 funções descobertas.
