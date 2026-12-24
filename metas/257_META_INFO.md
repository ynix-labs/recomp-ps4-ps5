# Meta 257 — Import PS4 e acesso inválido PS5

- **PS4:** identificar e resolver o import pendente `WslcK1FQcGI#p#n`, referenciado em `0x1C60DB8`, para avançar a inicialização.
- **PS5:** corrigir a decodificação de `cmp dword ptr [rip+disp32], imm8` sem `REX.W` em `0x7C4345`, cuja perda de alinhamento levava a controle de fluxo incorreto e à leitura inválida em `sub_7c3f20`.
- Validar as duas mudanças com testes, build principal e CTest; regenerar, compilar e executar os jogos um de cada vez nos diretórios de build existentes.
