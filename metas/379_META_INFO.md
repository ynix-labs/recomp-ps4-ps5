# Meta 379 — Inicializar o estado consultado em `0x515260`

## Objetivo

Determinar e corrigir o estado nulo em `0x515260` durante a reentrada por `sub_47210`, avançando o Limbo até a próxima etapa de startup ou o primeiro frame.

## Evidência

- A Meta 378 publicou o objeto de `sub_289d0` em `0x516e28` antes do construtor reentrante; a chamada em `guest_pc=0x318c5` deixou de falhar.
- GDB confirmou `sub_289d0 → sub_46d60 → sub_31880 → sub_47210`; em `sub_47210`, `0x516e28=0x2802520`, enquanto `0x515260=0`.
- Uma amostra do runtime ativo mostrou a pilha `MemorySpace::translate → MemorySpace::write_bytes → sub_2afe0 → sub_47210 → sub_31880`; isso localiza atividade no caminho do estado nulo, mas ainda não prova erro fatal.
- O comando de runtime limitado a 20 segundos retornou 124 e não registrou erro; nenhum primeiro frame foi confirmado.
- O aviso de shader `shaderBinarySize 624` versus `Program size 8720` permanece independente.

## Critérios

- Determinar que objeto/estado `sub_47210` espera em `0x515260` e onde deve ser inicializado.
- Implementar a correção mínima e adicionar teste direcionado quando aplicável.
- Passar CTest, medir cobertura, regenerar/compilar uma vez a build canônica e executar o Limbo.
- Registrar o próximo bloqueio ou confirmar diretamente o primeiro frame; atualizar documentação e publicar a meta validada.
