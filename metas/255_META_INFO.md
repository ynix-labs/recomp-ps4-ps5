# Meta 255 — Import PS4 e inicialização de módulo PS5

- PS4: mapear o NID ausente `2Tb92quprl0#p#n` para `libkernel::scePthreadCondInit` e implementar o handler HLE compatível com a ABI do projeto.
- PS5: executar o `DT_INIT` do módulo vinculado antes do ponto de entrada, inicializando suas tabelas estáticas e removendo o acesso à árvore nula em `sub_2b9da30`.
- Validar cada alteração com teste focado, CTest 6/6 e builds/runtime PS5 e PS4 em sequência.
