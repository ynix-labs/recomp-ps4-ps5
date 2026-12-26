# Meta 300 — Leitura inválida em `0x1a62fd` no bootstrap do Limbo

## Objetivo
Investigar o ponteiro inválido carregado durante a função `0x1a62f0` e avançar o Limbo após a Meta 299 remover a falha em `0x3bfc0`.

## Evidência
- A Meta 299 adicionou seeds decodificáveis e reduziu destinos indiretos sem registro de 48 para 34.
- O runtime agora falha ao ler `0x0400000100000027` em `guest_pc=0x1a62fd`.
- Em `0x1a62fa`, a função `0x1a62f0` carrega `RDI` de `[RCX]`; em `0x1a62fd`, tenta ler `[RDI+0x28]`.
- `0x1a62f0` foi alcançada como alvo indireto da chamada em `0x3bf39`.
- Permanecem destinos virtuais sem registro, incluindo `0x1baf20`, que não passou no preflight a partir desse endereço.

## Escopo
Identificar a origem dos argumentos da chamada em `0x3bf39`, validar o ponteiro passado a `0x1a62f0`, corrigir a causa da leitura inválida, adicionar teste direcionado, executar CTest e uma geração/execução canônica do Limbo e atualizar a documentação antes de publicar.

## Critérios de conclusão
- Não ocorre leitura inválida em `guest_pc=0x1a62fd`.
- A origem do ponteiro usado em `0x1a62f0` é explicada com evidência.
- CTest passa e o Limbo avança até um novo estado runtime documentado.
- Meta e documentação consolidada são atualizadas e publicadas.
