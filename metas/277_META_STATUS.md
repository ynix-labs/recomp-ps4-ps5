# Status — Meta 277

## Estado: Concluída

## Checklist
- [x] Encontrar o logger central e confirmar que a saída atual vai para stdout.
- [x] Adicionar timestamp/categoria, configuração UTF-8, níveis por ambiente e evento HLE em TRACE.
- [x] Incluir endereço guest nos avisos de salto/chamada indireta e etapas do bootstrap.
- [x] Imprimir resumo ao encerrar normalmente ou ao receber Ctrl+C/Ctrl+Break, com contadores e até cinco problemas recentes.
- [x] Reduzir ruído TRACE para uma linha por função HLE e mostrar frequência no resumo.
- [x] CTest passou 6/6, incluindo teste de saída UTF-8, alvo guest e resumo.
- [x] Regenerar e compilar Limbo no único diretório `build`.
- [x] Validar a saída final UTF-8 e o resumo após Ctrl+C; o primeiro bloqueio repetido é `JmpReg` para `0x192D00`.

## Evidência
- CTest: 6/6 suítes aprovadas.
- Executável: `games/build/standalone/Limbo/build/Limbo.exe` (55.518.976 bytes).
- Execução iniciada na pasta de Limbo; `data.pak` foi montado. UTF-8 exibiu acentos corretamente.
- Ao interromper com Ctrl+C: resumo mostrou 190 chamadas HLE, 0 syscalls desconhecidas, 3 alvos indiretos sem registro (`0x192D00`) e HLE mais chamada `std::ios_base::Init::Init` (190 vezes).
- O prompt `Pressione ENTER para fechar esta janela` permaneceu visível; a execução só encerrou após ENTER.
- A execução foi interrompida durante o bootstrap; ainda não abriu janela gráfica nem mostrou primeiro frame.
