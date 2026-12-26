# Status — Meta 310

## Estado: Em andamento

## Checklist
- [x] Reproduzir a leitura inválida em `0x1bb133` na execução normal do Limbo.
- [x] Confirmar por GDB que o alocador reutiliza o bloco `0x160bc00` ainda contendo `textures/white.gnf`.
- [x] Localizar a liberação de `0x160bc00` e a tradução de `ADD RDX,RAX` sem atualização de flags antes do `JE`.
- [x] Corrigir as flags de `ADD reg, reg` para 32 e 64 bits e adicionar teste de regressão.
- [x] Executar CTest (6/6), build canônica do Limbo, cobertura do SELF e execução normal.
- [x] Registrar o próximo gargalo/estado do primeiro frame, atualizar a documentação e publicar no GitHub.

## Evidência da execução
- Em 28/12/2026 às 17:49:54, `python tools/ynix_query.py run limbo --seconds 8` montou `data.pak` e reproduziu leitura inválida em `0x1bb133`; sem janela ou primeiro frame.
- Captura GDB de 17:55:53: no pedido de alocação de 20 bytes, a lista livre tinha `{0x160bc00, 0x20}` como primeiro bloco. Captura separada confirmou a liberação desse endereço em `scec_free`, chamada por `sub_2d910` no caminho iniciado por `sub_1ba500`.
- O C++ gerado para `0x1a97bf` não atualiza flags; `0x1a97c2` testa ZF com `JE`. A implementação de `OpKind::AddRegReg` em `src/emitter/cpp_emitter.cpp` contém apenas a soma do registrador, sem flags.
- O emissor agora atualiza CF, ZF, SF, OF e PF em `ADD reg, reg`, com semântica de 32/64 bits. O teste Meta 310 valida `ADD RDX,RAX` seguido de `JE` e o zero-extension de `ADD EAX,EDX`.
- `cmake --build build --parallel 2` passou; `ctest --test-dir build --output-on-failure` passou 6/6 em 45,91 s.
- `python tools/ynix_query.py build limbo --generate --jobs 2` concluiu com código 0. O código gerado em `0x1a97bf` agora calcula e grava ZF antes de `JE` em `0x1a97c2`.
- `python tools/ynix_query.py run limbo --seconds 15` permaneceu ativo até o limite de 15 s e não repetiu a leitura inválida em `0x1bb133`. Surgiram três avisos para `source=0x1930bb`, alvo indireto `0x192d00`; nenhum log confirmou primeiro frame.
- `ps4recomp --report-json work/limbo/eboot.bin`: 10.662 funções, 611.745 instruções, 2.454 desconhecidas, 142 NIDs mapeados e 3 placeholders (145/547 resolvidos; 99,5989% de instruções decodificadas).
