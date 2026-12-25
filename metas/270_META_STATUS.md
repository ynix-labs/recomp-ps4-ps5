# Status — Meta 270

## Estado: Concluída (100%)

## Checklist
- [x] Identificar a origem do valor `/libexec`: `sub_184da0` deixa vazia a sequência criada a partir de `Config`; `sub_188720` então chama `sub_189720` com índice zero e base nula.
- [x] Confirmar no GDB a string, o delimitador, a saída vazia e a pilha que chega a `scec_strlen`.
- [x] Separar a correção do componente final na Meta 272.
- [x] Registrar que a causa persiste mesmo com `data.pak` montado; a falta de assets foi descartada como origem deste acesso.
