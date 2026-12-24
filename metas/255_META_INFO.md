# Meta 255 — Import PS4 e ponteiro inválido PS5

- PS4: identificar e mapear o import ausente `2Tb92quprl0#p#n` reportado em `0x1C60908`, seguindo o módulo e a ABI do import para uma implementação HLE mínima e correta.
- PS5: rastrear o acesso inválido `0x48535641e5890019` na função `sub_2b9da30` após o inicializador ultrapassar a falha de canário; corrigir a causa no estado de memória, registradores ou HLE que alimentar esse ponteiro.
- Validar os dois caminhos com testes focados e CTest, regenerar e compilar PS5 e PS4 em sequência, executar cada alvo isoladamente e medir novamente a cobertura dos ELFs.
