# Status — Meta 265

## Estado: Concluída (100%)

## Evidência inicial
- Após a Meta 264, o Limbo passou pelo import `sceKernelReadTsc` em `0x511018`.
- O novo primeiro erro é `Unresolved import sqWytnhYdEg#o#n at 0x510BE8`.
- O NID corresponde ao construtor `_ZNSt8ios_base4InitC1Ev` (`std::ios_base::Init::Init`) da libc PS4.
- O NID foi registrado e direcionado ao handler HLE `scec_ios_base_init`, que preserva o ponteiro `this` do construtor.
- Os testes do handler e do resolver passaram; `ctest --test-dir build --output-on-failure` passou 6/6 e a cobertura registrou 130/547 NIDs resolvidos.
- O C++ do Limbo foi regenerado e compilado; a execução avançou e parou em `-Bl9-SZ2noc#o#n` em `0x510BF8`, alvo da Meta 266.

## Checklist
- [x] Registrar o NID do construtor e o handler HLE.
- [x] Adicionar teste direcionado.
- [x] Compilar e passar `ctest --test-dir build --output-on-failure`.
- [x] Regenerar/recompilar e executar o Limbo; registrar o próximo gargalo.
