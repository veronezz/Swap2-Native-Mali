# Swap2 Native Mali · evolução até G35

Projeto experimental independente para Android ARM64. Referência de teste em 14/12/2026 — Edge 60 Pro, Mali-G615 MC6, Ocarina of Time, atualização 131072. O histórico descreve o que cada versão tentou ou implementou. As opções de diagnóstico antigas podem omitir partes do cenário.

## Compatibilidade inicial

| Versão | Alteração e decisão |
|---|---|
| V1 | Divisão de alocações e ajuste de link com zlib, conforme o registro da V2A. |
| V2A | Preparação de views R32_UINT em imagens HDR e diagnóstico de Android Hardware Buffer. |
| V2B | WG32 para tarefas e mesh com subgrupos de 16 e grupos de 32. Crédito ao trabalho da PR 557 do DroidPlay Core. |
| V2C | Correção da interface OpEntryPoint no SPIR-V 1.4 ou superior. |
| V3A/B | Comparação do caminho de shaders VS_FRAG ligado e desligado. |
| V3B2 | Revisão da abertura e do caminho de vídeos sem rede neural. |

## Memória e reconstrução do cenário

| Versão | Progresso |
|---|---|
| G1 | Pressão de memória na passagem para o 3D. |
| G2 | Sondagem de views e teste com A4 para reduzir texturas. |
| G3 | Compactação, blocos de 8 MiB e contagem de formatos BC. Ainda houve tela preta. |
| G4 | Empacotamento de BC6H e testes A6 de luz e folhas. |
| G5 | Espera por fence em intervalos de submissão. |
| G6 | Instrumentação de fases dos passes de profundidade. |
| G7 | Identificação dos desenhos associados à falha. |
| G8 | Divisão experimental de índices. |
| G9 | Testes ZBatch, ZProbe e ZSkip para isolar desenhos problemáticos. |
| G10 | Diagnóstico por shaders e alvo, independente do total de índices. |
| G11 | Investigação do alvo de profundidade de 12.288 × 12.288 e de falhas do tiler. |
| G12 | Isolamento da interface 2D por estado gráfico. Pode remover geometria. |
| G13 | Restauração progressiva do 3D. Modo 4 também aceita passes menores de profundidade. |
| G14 | Validação de intervalos de memória e descarte conforme a RAM disponível. |
| G15 | Redução experimental do alvo de profundidade. Sombras continuam em avaliação. |
| G16 | Priorização de shaders lentos, reuso de imagens e comparação com A7. |
| G17 | Diagnóstico de recusas de MapPhysicalMemory e teste de margem do pool. Margem atual de 0 MiB. |
| G18 | Agrupamento de alocações e comparação entre pipelines completos e bibliotecas. |
| G19 | Níveis de textura reduzidos, previsão de mesh e ajustes de oclusão. Previsão desligada no perfil atual. |

## Pipelines e estabilidade

| Versão | Progresso |
|---|---|
| G20 | Correção do compartilhamento de logs, retorno às bibliotecas gráficas Vulkan (GPL) e seleção de chaves aprendidas. |
| G21 | Pares lentos, descarte de pipelines inativos e proteção de texturas recriadas. |
| G22 | Limite de consultas negativas ao cache GPL e teste sem preparação. |
| G23 | Antecipação seletiva em segundo plano, retenção de pipelines reutilizados e ajuste de filtragem. |
| G24 | Faixa intermediária de pressão com descarte limitado, revisão da ordem de preparo e compartilhamento de cache. |
| G25 | Prioridade de rotas e controles físicos. Mantém a identificação nativa da G24. |
| HOT26 | Comparação de limites de preparo e idade de descarte de texturas. |
| Probe27 | Até quatro novas consultas após suspensão do cache, com intervalo após erro. |
| Probe28 | Controle de retomada por tempo e tentativas, sem dormir na thread de renderização. |

## Imagem, interface e desempenho

| Versão | Progresso |
|---|---|
| G29 | Escala bilinear e suavização adicional opcional. |
| G30 | Medição de links GPL e tratamento de envio de texturas. |
| G31 | Ordenação por variantes, revisão de limites de profundidade e lotes de 32/48. A9/SemNPC excluído do perfil atual. |
| G32 | Luz solar, renovação de descritores e priorização de pares aprendidos. |
| G33 | Preparação, reuso, envio de texturas e experimento com objetos. |
| G33R1 | Controles separados para esses quatro caminhos. Objetos experimentais desligados. |
| G34 | Controles, cache e gráficos no app principal. Anisotropia, retenção opcional e opções de tela. O preenchimento lateral não amplia a câmera. |
| G34R1 | Contador usa o total selecionado. Na sessão 214826 foram 79 de até 93 com 4.012 disponíveis. A sessão terminou quando o app foi retirado dos recentes. |
| G35 | Perfil por título, união verificada de overlays, prioridade para cinco pares lentos e redução de logs repetitivos. Testes separados de sincronização e reuso. Ganho de FPS pendente de medição. |

## Referência da G34R1

O intervalo entre os quadros 1702 e 2124 durou 117,48 s, média de 3,59 FPS. Entre 4081 e 4775 foram 18,46 FPS. Os trechos podem incluir menus, carregamento ou mudanças de câmera. O log não identifica a localização. O alerta térmico vermelho veio no fim. A névoa foi reativada segundo o teste do usuário, sem comparação controlada.

No quadro 3111, 21.688 dos 21.992 ms foram contabilizados na criação de uma pipeline. A GPU ficou ocupada por 84 ms. As esperas registradas na oitava parte tiveram mediana de 20,18 ms em 3.607 amostras. Há sobreposição de trabalho, portanto esse tempo não equivale a ganho potencial. O cache indicou 9.927 recriações após 12.328 descartes em uma leitura cumulativa. Reduzir pausas de compilação e aumentar a taxa sustentada são metas medidas separadamente.

## 15/12/2026 · G35 B no Edge 60 Pro

Mali-G615 MC6, Valhall Fix v3. A sessão 001350 registrou merged=1 e PART_WAIT=12. Preparação de 89 chaves selecionadas entre 4.014 disponíveis. Em 3.363 amostras da parte 12, a mediana da espera foi 34,18 ms. O tempo da parte 8 da G34R1 mede outro ponto da fila. A geração de quadros foi ligada durante o teste e houve alerta térmico. O usuário encerrou a sessão. Falta comparar A e B na mesma rota.

O gerador agora verifica instalações existentes sem exigir as pastas antigas e aceita um ZIP local. O launcher no código-fonte usa as releases de veronezz/Swap2-Native-Mali. APKs anteriores à mudança precisam de uma atualização manual.

## G35R1 · Atualizador Mali

- Android ARM64, pacote `com.swap2maliv1`, versão `0.2.5.36-beta`, código 40.
- O atualizador consulta as releases de [veronezz/Swap2-Native-Mali](https://github.com/veronezz/Swap2-Native-Mali/releases). A primeira atualização da G35 é manual. A instalação exige o mesmo certificado. Guarde os saves antes de atualizar. O Android pode recusar a volta ao código 39.
- O núcleo gráfico e os perfis da G35 foram mantidos. O teste no Edge 60 Pro foi feito com a G35 B. A G35R1 ainda precisa de confirmação no aparelho.
- [Fontes da migração](../mali-g35r1/README.md). SHA-256 do APK enviado pelo mantenedor — `ab2b5de5cba61ab2e5cf024c5329fac9324b7b3e5e9aa88873606dd6585d57e4`.
