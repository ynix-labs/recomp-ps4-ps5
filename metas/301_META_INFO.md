# Meta 301 — Leitura inválida em `0x1bb133` no bootstrap do Limbo

## Objetivo
Investigar a leitura inválida em `guest_pc=0x1bb133` dentro de `sub_1baf20` após a Meta 300 remover todos os alvos indiretos sem registro.

## Evidência
- A Meta 300 semeou os destinos indiretos decodificáveis; o runtime passou de 34 para zero destinos sem registro.
- O novo erro lê `0x14975c798` em `guest_pc=0x1bb133`.
- A instrução guest é `MOV EDX, dword ptr [RBX + RCX*4 + 0x298]`.
- GDB capturou `RBX=0x6143d0` e `RCX=0x5245204c` (`"L ER"`) no ponto da leitura; os demais argumentos incluem os bytes `"FATA"`, `" Mis"` e `"sing"`.
- Em uma captura na entrada de `sub_1baf20`, os argumentos guest já continham os trechos `RSI="L ER"`, `RDX="FATA"`, `R8=" Mis"`, `R9="sing"` e `RCX="ROR:"`. Portanto, esses valores textuais chegam antes da leitura indexada; ainda falta identificar por que esse destino virtual os interpreta como índice.
- O caller `sub_1a9650` prepara os seis argumentos a partir de campos de um registro em memória antes da chamada indireta de vtable. A origem concreta desses campos e a identidade semântica do método ainda não foram confirmadas.
- A vtable do objeto guest contém `0x1baf20` no slot `+0x20`, confirmando que o alvo resolvido é o endereço armazenado no objeto.
- Uma execução completa iniciada na pasta correta (`games/build/standalone/Limbo`, com `data.pak` montado) reproduziu a mesma leitura inválida em `0x1bb133`; a pasta de trabalho não explica a falha.
- O rastreamento do VFS confirmou que o jogo abre `/app0/limbo_boot.pkgps4`, lê campos de 4 bytes repetidamente, depois abre `/app0/settings.txt` e tenta `/app0/Textures/White.gnf`; a última abertura retorna `-1`.
- O `data.pak` tem 34 entradas e contém `limbo_boot.pkgps4`, mas não tem uma entrada direta para `/app0/Textures/White.gnf`. O VFS atual faz busca exata nas entradas e não expõe conteúdo interno do pacote.
- Após a resolução pelo índice da Meta 302, a abertura retorna descritor 103 e o jogo lê 8 bytes; a falha em `0x1bb133` ainda ocorre. A causa da leitura inválida permanece aberta.
- A execução terminou com `HLE=509`, zero syscalls desconhecidas e zero alvos indiretos sem registro. Ainda não chegou ao primeiro frame.
- A função `sub_1baf20` começa em `0x1baf20`; preflight decodifica 94 instruções e encontra opcode desconhecido mais adiante, em `0x1bb19c`.

## Escopo
Rastrear a origem dos argumentos e da estrutura indexada em `sub_1baf20`, determinar se o problema vem de dados/ABI ou de instrução ainda não suportada, corrigir a causa, adicionar teste direcionado, executar CTest e uma geração/execução canônica do Limbo e atualizar a documentação antes de publicar.

## Critérios de conclusão
- Não ocorre leitura inválida em `guest_pc=0x1bb133`.
- A origem do índice e do texto recebido por `sub_1baf20` é explicada com evidência.
- CTest passa e o Limbo avança até um novo estado runtime documentado.
- Meta e documentação consolidada são atualizadas e publicadas.
