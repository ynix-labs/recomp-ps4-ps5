# Meta 379 — Inicializar o estado consultado em `0x515260`

## Objetivo

Corrigir a ordem de inicialização que deixa `0x515260` nulo durante a reentrada por `sub_47210`, avançando o Limbo até a próxima etapa de startup ou o primeiro frame.

## Evidência

- A Meta 378 publicou o objeto de `sub_289d0` em `0x516e28` antes do construtor reentrante; a chamada em `guest_pc=0x318c5` deixou de falhar.
- GDB confirmou `sub_289d0 → sub_46d60 → sub_31880 → sub_47210`; em `sub_47210`, `0x516e28=0x2802520`, enquanto `0x515260=0`.
- Uma amostra do runtime ativo mostrou a pilha `MemorySpace::translate → MemorySpace::write_bytes → sub_2afe0 → sub_47210 → sub_31880`; isso localiza atividade no caminho do estado nulo, mas ainda não prova erro fatal.
- O comando de runtime limitado a 20 segundos retornou 124 e não registrou erro; nenhum primeiro frame foi confirmado.
- O aviso de shader `shaderBinarySize 624` versus `Program size 8720` permanece independente.
- Análise de fluxo: `sub_1ad25` chama `sub_289d0` antes de `sub_2f970`; `sub_2f970` é quem chama `sub_2aea0` e grava o objeto em `0x515260`.
- A chamada `sub_2f970` ocorre originalmente em `0x1b0e1`, tarde demais para a reentrada de `sub_289d0` em `0x28a0b` → `sub_46d60` → `sub_31880` → `sub_47210`.

## Critérios

- Identificar o objeto/estado que `sub_47210` espera em `0x515260` e seu ponto de inicialização.
- Executar `sub_2f970` uma vez após a publicação de `0x516e28` e antes da chamada reentrante em `0x28a0b`; omitir a chamada tardia em `0x1b0e1` e preservar o estado de registradores do chamador.
- Adicionar teste direcionado da ordem de emissão.
- Passar CTest, medir cobertura, regenerar/compilar uma vez a build canônica e executar o Limbo.
- Registrar o próximo bloqueio ou confirmar diretamente o primeiro frame; atualizar documentação e publicar a meta validada.
