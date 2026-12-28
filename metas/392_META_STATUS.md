# Status — Meta 392

## Estado: Em andamento

- [x] Identificar o parser, o chamador imediato e o carregador anterior.
- [x] Capturar registradores e slots locais no ramo de erro do parser.
- [x] Correlacionar o buffer de entrada `0x171E2A0` ao tamanho `0x270` no frame chamador.
- [x] Capturar os primeiros 32 bytes do buffer; ainda não identificam o registro de origem.
- [x] Registrar o cabeçalho do objeto de origem, incluindo o campo não classificado `0x3949A6C5`.
- [ ] Relacionar o ponteiro do buffer à chave/registro de recurso carregado.
- [ ] Corrigir a causa comprovada e adicionar/ajustar teste.
- [ ] Passar CTest e build canônica do Limbo.
- [ ] Executar o Limbo e registrar submits GNM e flips.
- [ ] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- 30 segundos de runtime: buffers registrados; zero submits GNM; zero flips.
- Diagnóstico guest: `shaderBinarySize 624` e `Program size 8720` em `0x219D90`.
- A execução segue ativa até o timeout do harness; não há primeiro frame.
