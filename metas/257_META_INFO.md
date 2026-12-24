# Meta 257 — Import PS4 e acesso inválido PS5

- **PS4:** identificar e resolver o import pendente `WslcK1FQcGI#p#n`, referenciado em `0x1C60DB8`, para avançar a inicialização.
- **PS5:** identificar a origem do ponteiro que leva à leitura de 1 byte em `0xffffffffd3ae5aa0`, no caminho de `sub_7c3f20` (caller RVA `0x441f32`), e corrigir sua causa.
- Validar as duas mudanças com testes, build principal e CTest; regenerar, compilar e executar os jogos um de cada vez nos diretórios de build existentes.
