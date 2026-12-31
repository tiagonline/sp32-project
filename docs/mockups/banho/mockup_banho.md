# Mockup — Cena Banho Interativa

> **Status:** só mockup (zero alteração de código do firmware).
> **Base:** `main` @ `4f193b2` (molde: Comer interativo + Dormir interativo).
> **Ativos reais reutilizados:** `bathroom_pixel()` (`custom/src/muse_pixel_juquinha_v3.c` L4206–4282), banheira/escova/espuma/bolhas atuais (L4705–4804), `jq_dog_{neutro,ouvindo,triste}` (`assets/juquinha_art_v2.h`), `jq_face.h`, fonte 3×5 e fator de calor `jq_temp_heat()` (`custom/include/jq_sky.h` L48–60). **Nenhum cenário novo inventado** — toalha rosa (`x=16..52, y=106..150`) e chuveirinho (`x=178..212, y=80..126`) reaproveitam os próprios elementos da parede do banheiro real.

---

## Visão geral

![Prancha geral da cena Banho](prancha_geral_banho.png)

## Destaque: Recusa de banho já limpo e fuga da espuma

![Destaque recusa de banho já limpo](destaque_recusa_ja_limpo.png)

---

## Telas individuais (466×466, máscara redonda AMOLED)

| Estado | Tela | Resumo curto |
| --- | --- | --- |
| **Hoje (antes)** | ![Atual na main](00_atual_hoje.png) | Reprodução fiel do Banho atual (`muse_pixel_juquinha_v3.c` L4705–4804): banheiro pixel, escovinha seguindo o dedo, espuma 3 níveis, bolhas estourando e enxágue automático no fim. |
| **1. Sujo na banheira** | ![Sujo na banheira](01_sujo_na_banheira.png) | Manchinhas de terra, linhas de cheiro, água turva e barra vermelha. Patinho de borracha boiando. Escovinha destacada à direita (`ESFREGA COM ESCOVA`). |
| **2. Esfregando com espuma** | ![Esfregando com espuma](02_esfregando_espuma.png) | Etapa 1/3: arrastar a escovinha pinta espuma em até 3 níveis na grade real (`8×5`) e gera bolhas que sobem. **Limpeza sobe conforme esfrega**, não de uma vez. |
| **3. Enxaguando** | ![Enxaguando](03_enxaguando.png) | Etapa 2/3: chuveirinho sai do suporte real à direita ligado por mangueira flexível desenhada por código (`ARRASTA O CHUVEIRO`). Jatos derretem a espuma onde passam. |
| **4. Secando** | ![Secando](04_secando.png) | Etapa 3/3: toalha rosa sai do varal real à esquerda (deixando o varal vazio) para secar as gotinhas do pelo (`USA A TOALHA!`). |
| **5. Sacudindo** | ![Sacudindo](05_sacudindo.png) | Fim do banho: orelhas em pé (`jq_dog_ouvindo`), arcos laterais e gotinhas voando em parábola (`SACUDINDO! / SPLASH!`). |
| **6. Cheiroso** | ![Cheiroso](06_cheiroso.png) | Selo `CHEIROSO`, brilhos dourados subindo, barra de limpeza cheia, patinho boiando e dica curta `TOQUE PRA VOLTAR`. |
| **7. Recusa (já limpo)** | ![Recusa já limpo](07_recusa_ja_limpo.png) | Com limpeza alta, na 1ª tentativa ele foge da espuma pro lado (`SAI ESPUMA!`, ver prancha de destaque acima). Ao insistir: cara de `DE NOVO?`, patinha barrando com X vermelho, vinheta vermelha igual ao Comer e **`-5 HUMOR`**. |
| **8. Sujo demais adoece** | ![Sujo demais adoece](08_sujo_adoeceu.png) | Com `hygiene < 25` por muito tempo, manchas + cara abatida + selo `-2 SAUDE / 2 MIN` (regra que **já existe** em `juquinha.c` L65–66). |
| **9. Variação: água fria no calor** | ![Água fria no calor](09_agua_fria_calor.png) | Quando `jq_temp_heat()` está ativo (dias quentes, > 28 °C), sol mais forte na janela, água azul-gelo com reflexos e Juquinha feliz (`DELICIA!`). |

---

## Gestos em sequência (máximo de 3 opções de toque na cena)

Todas as 3 ferramentas são **diegéticas** (reaproveitam os objetos reais do banheiro, sem botões extras flutuando sobre a tela redonda) + o botão redondo Voltar (`116, 214, r=11`) padrão de navegação:

1. **Escovinha** (apoiada à direita da banheira): esfregar sobre o Juquinha pinta a grade de espuma (`0..3`) e sobe a limpeza gradualmente até liberar o enxágue.
2. **Chuveirinho** (suporte real à direita `x=178..212, y=80..126`): arrastar sobre o Juquinha para derreter a espuma com jatos d'água (`ENXAGUANDO`).
3. **Toalha** (varal real à esquerda `x=16..52, y=106..150`): arrastar sobre o Juquinha molhado para secar; ao concluir, dispara a **sacudida** com gotinhas e fecha com **CHEIROSO**.

> Dicas de texto no topo ficam sempre curtas e legíveis (1 linha, fonte 3×5 com contorno escuro): `ESFREGA COM ESCOVA`, `FAZ ESPUMA!`, `ARRASTA O CHUVEIRO`, `USA A TOALHA!`, `SPLASH!`, `TOQUE PRA VOLTAR`.

---

## Regras e anti-farm

- **Limpeza gradual:** `hygiene` sobe **conforme esfrega** (e fecha ao enxaguar/secar), nunca pulando de 10 → 100 em uma única chamada na cena.
- **Anti-farm (mesmo molde do Comer):** sair pelo botão Voltar/swipe e reentrar na cena **não paga recompensa de novo nem zera a espuma/etapa** em andamento. O estado da sessão (ex.: `jq_banho_session_t`, molde de `jq_comer_meal_t` em `jq_care_scenes.h` L129–153) fica fora da cena e guarda etapa, espuma e se o banho já foi concluído até a higiene cair novamente.
- **Recusa de já limpo:** entrar/tentar esfregar com limpeza alta (ex.: `> 90`, mesmo limiar do Comer) faz o Juquinha fugir da espuma na 1ª tentativa; insistir aplica **`-5` de humor** (sem alterar higiene).
- **Sujo demais adoece:** `hygiene < 25` já reduz `health` em `-2` a cada 2 min (`juquinha.c` L65–66) e ativa humor `JQ_EMO_SARCASTIC` (L35).
- **Variações:** patinho de borracha boiando na banheira; água fria no calor guiada por `jq_temp_heat()` / `s_temp_heat` (sem dado de clima, fica na água normal); fuga da espuma quando emburrado ou já limpo.

---

## Viabilidade no desenho por código atual (sem sprite pesado)

Todos os elementos novos **cabem 100% no desenho procedural existente**, com **0 bytes novos de sprite em flash**:

| Elemento novo | Como desenhar | Custo estimado | Cabe sem sprite? |
| --- | --- | --- | --- |
| **Chuveirinho + mangueira** | Curva Bézier simples (18 segmentos `fg_seg`) saindo de `(210, 118)` até a ducha (`fg_ellipse_n`) + raios d'água `fg_seg` | ~20 linhas C, 0 B flash | Sim |
| **Toalha móvel** | Mesmo `in_rrect` + listras rosa/branco já existentes em `bathroom_pixel()` L4252–4258; só omite da parede quando `dragging_towel` | Reuso puro, 0 B flash | Sim |
| **Patinho de borracha** | 1 elipse corpo + 1 círculo cabeça + 2 triângulos (bico/rabo) + 1 px olho | ~14 linhas C, 0 B flash | Sim |
| **Gotinhas da sacudida** | 2 arcos laterais `fg_ring` + 10–12 gotinhas (`in_circle` + `in_tri`) em parábola por `t` | ~15 linhas C, 0 B flash | Sim |
| **Manchas de sujeira / água fria** | Pequenos círculos marrons (`in_circle`) + reflexos diagonais claros na água quando `s_temp_heat > 0` | ~12 linhas C, 0 B flash | Sim |

> **Alternativa caso a mangueira de 18 segmentos pese no ESP32:** trocar por 1 arco simples ou 3 segmentos retos com `fg_seg` — mesmo efeito visual com custo mínimo por frame.

---

## Pontos de atenção antes de qualquer código

### 1. Conflitos diretos com testes atuais
- **`custom/tests/test_care.c` (linhas 13–15):**
  ```c
  st.needs.hygiene = 10;
  jq_event(&st, JQ_EV_BATH, 0);
  assert(st.needs.hygiene == 100);
  ```
  Hoje `JQ_EV_BATH` (`juquinha.c` L126–129) seta limpeza para `100` de uma vez. **Recomendação (mesmo molde do Comer com `JQ_EV_BITE` vs `JQ_EV_FEED`):** manter `JQ_EV_BATH` intacto para compatibilidade e criar evento incremental separado (ex.: `JQ_EV_SCRUB`) + evento de recusa/insistência (ex.: `JQ_EV_BATH_REFUSE` para `-5 humor`).
- **`custom/tests/test_care_scenes.c` (linhas 56–115):**
  - **L56–65:** espera que `jq_care_scene_scrub()` sozinho conclua o banho e retorne `JQ_CARE_ACT_REWARD`. Na nova regra, esfregar até o fim avança para `ENXAGUAR` (não conclui sem enxaguar e secar).
  - **L104–110:** espera que `rinse_ms` inicie automaticamente **depois** de `s.done`. Na nova regra, enxaguar é uma etapa ativa antes de secar e sacudir.
  - **L128–130:** assume que `jq_care_scene_start()` zera estado. Para o anti-farm, a entrada da cena Banho deve receber o estado salvo de sessão (`jq_banho_session_t`), mantendo espuma e etapa entre sair e reentrar.

### 2. Taxa de atualização (12,5 fps)
- **`custom/src/muse_pixel_juquinha_v3.c` (linhas 5399–5406):** hoje **`PAGE_BANHO` não está na lista `JQ_REDRAW_KIND_ANIMATED`** (cai em `JQ_REDRAW_KIND_PARTIAL`). Para arrastar escovinha, chuveirinho e toalha sem deixar rastro na tela — exatamente como `PAGE_COMER` — `PAGE_BANHO` precisa entrar em `JQ_REDRAW_KIND_ANIMATED` (`bucket = s_t / 0.08f`, teto de 12,5 fps).
