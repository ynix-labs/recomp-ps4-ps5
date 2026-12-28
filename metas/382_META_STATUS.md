# Status — Meta 382

## Estado: Em andamento

- [x] Confirmar encerramento normal após resolver `0x2F930`.
- [ ] Expor `guest_pc` final e endereço dos callbacks de saída não registrados.
- [ ] Validar testes, build canônica e runtime.
- [ ] Atualizar a documentação e publicar no GitHub.

## Medição inicial

- Runtime encerra em aproximadamente 1,8 s com RAX=0, zero destinos indiretos pendentes e sem primeiro frame confirmado.
- Os logs atuais não identificam o `guest_pc` final nem os callbacks guest rejeitados.
- Aviso shader registrado em stderr; causalidade ainda desconhecida.
