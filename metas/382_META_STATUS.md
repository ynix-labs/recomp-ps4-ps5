# Status — Meta 382

## Estado: Concluída (100%)

- [x] Confirmar encerramento normal após resolver `0x2F930`.
- [x] Emitir o `guest_pc` final e o endereço de callbacks de saída não registrados.
- [x] Build raiz concluído; CTest 6/6 e testes das ferramentas 11/11 aprovados.
- [x] Regenerar e compilar a build canônica e executar o Limbo com os novos diagnósticos.
- [x] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- Runtime encerra em aproximadamente 1,8 s com RAX=0, zero destinos indiretos pendentes e sem primeiro frame confirmado.
- Os logs atuais não identificam o `guest_pc` final nem os callbacks guest rejeitados.
- Aviso shader registrado em stderr; causalidade ainda desconhecida.
- Diagnóstico: `guest_pc=0x38AF4B` na saída normal, com RAX=0; 113 callbacks guest não registrados, 74 endereços distintos. Ainda sem primeiro frame.
