# Status — Meta 276

## Estado: Em andamento

## Checklist
- [x] Reproduzir a ausência de janela no executável Limbo PS4 atualizado.
- [x] Capturar a pilha da thread principal dentro de `sub_2ed090`.
- [x] Capturar dois hits consecutivos com os mesmos registradores guest e a chave `0x2800`.
- [ ] Mapear os nós `0x570090`/`0x5700A0` e confirmar o ramo guest repetido.
- [ ] Corrigir a causa comprovada e adicionar regressão.
- [ ] Passar CTest, recompilar e executar até verificar janela/primeiro frame.
