# Mockup — Cena Dormir Interativa

> **Status:** só mockup (zero alteração de código do firmware).
> **Base:** `main` @ `4f193b2` (após Comer interativo).
> **Molde:** cena Comer (`custom/include/jq_care_scenes.h`, `custom/src/muse_pixel_juquinha_v3.c`).
> **Ativos reais reutilizados:** `jq_bg_luzes` (`assets/juquinha_art_v3.h`, 233×233), `jq_dog_neutro` e `jq_dog_triste` (`assets/juquinha_art_v2.h`, 140×140), fonte 3×5, `jq_face.h` e paleta real de `JQ_FOOD_JABUTICABA`. **Nenhum cenário novo inventado** — o abajur usado é o próprio abajur que já existe à direita em `jq_bg_luzes` (cúpula em `x=179..213, y=96..121`).

---

## Visão geral

![Prancha geral da cena Dormir](prancha_geral_dormir.png)

## Destaque: Resmungo × Acordar puto (3 toques)

![Destaque resmungo versus acordar puto](destaque_resmungo_vs_puto.png)

---

## Telas individuais (466×466, máscara redonda AMOLED)

| Estado | Tela | Resumo curto |
| --- | --- | --- |
| **Hoje (antes)** | ![Atual na main](00_atual_hoje.png) | Reprodução fiel do Dormir atual (`muse_pixel_juquinha_v3.c` L4831–4851): quarto escuro (`dim565 55%`), caminha, cobertor fixo, `Zzz` e barra de energia. Um toque acorda e volta. |
| **1. Acordado na cama** | ![Acordado na cama](01_acordado_na_cama.png) | Entrada com abajur aceso (halo quente do próprio `jq_bg_luzes`), cordinha destacada sob a cúpula (`PUXA A CORDINHA`), cobertor dobrado no pé da cama e olhos sonolentos entreabertos. |
| **2. Luz apagada** | ![Luz apagada](02_luz_apagada.png) | Após puxar a cordinha: cúpula e halo apagam, quarto escurece, cordinha balança. Contorno dourado tracejado e seta acima do cobertor convidam a arrastar (`ARRASTA O COBERTOR`), no mesmo padrão visual do Comer. |
| **3. Coberto dormindo** | ![Coberto dormindo](03_coberto_dormindo.png) | Cobertor xadrez azul puxado sobre o corpo (`y=144..196`, mesmas cores atuais), olhinhos fechados (`JQF_SONO`), `Zzz` subindo à esquerda e energia recuperando `+2` a cada 2 min. |
| **4. Sonhando — osso** | ![Sonhando com osso](04_sonhando_osso.png) | Nuvem de sonho desenhada por código (`in_circle`) saindo da testa do Juquinha com ossinho vetorial leve (borda + preenchimento creme/sombra). |
| **5. Sonhando — bola** | ![Sonhando com bola](05_sonhando_bola.png) | Mesma nuvem com bolinha colorida (vermelho, amarelo e azul, mesmo espírito de `JQI_BOLA`), sem sprite extra. |
| **6. Sonhando — jabuticaba** | ![Sonhando com jabuticaba](06_sonhando_jabuticaba.png) | Mesma nuvem com jabuticabas reaproveitando a paleta real do Comer (`rgb565(56,28,82)` e brilho `rgb565(190,170,232)`). |
| **7. Resmungo (1–2 toques)** | ![Resmungo](07_resmungo.png) | 1º e 2º toques no Juquinha dormindo **não acordam**: sobrancelha franzida, olhinhos espremidos, tremidinha leve, balão `HMM..` / `PARA..` e contador discreto `1/3` ou `2/3` em bolinhas (mesma gramática das bocadinhas do Comer). Energia continua subindo. |
| **8. Acordar puto (3 toques)** | ![Acordar puto](08_acordar_puto.png) | 3º toque acorda em `D_PUTO` / `JQF_BRAVO`, luz volta, cobertor bagunçado, balão `EI! DORMIR!`, bolinhas `3/3` cheias e vinheta vermelha na borda (raio `102`/`112`, igual à dor de barriga do Comer). Se energia < 50: selo `-10 HUMOR`. |
| **9. Sem dormir (bocejo e recusa)** | ![Sem dormir bocejo e recusa](09_bocejo_recusa.png) | Estado com energia baixa (`< 20`): barra vermelha, bocejo de boca aberta e recusa ao tentar Brincar ou Estudar (`SEM BRINCAR/ESTUDAR`), convidando a puxar o cobertor. |

---

## Gestos (máximo de 3 opções de toque na cena)

Seguindo o limite de **no máximo 3 opções de toque por cena** (+ o botão redondo Voltar `116, 214, r=11` padrão de navegação, que mantém dormindo e volta pra Cuidar):

1. **Cordinha do abajur** (tocar ou puxar pra baixo): liga/apaga a luz do quarto. Coordenada sugerida na grade lógica 233×233: âncora `(186, 121)` sob a cúpula real, bolinha em `(186, 149)`, hitbox circular generosa (`r=18`) para não conflitar com a cama (`x=36..170`).
2. **Cobertor** (arrastar pra cima para cobrir; pra baixo para descobrir): mesmo padrão de `press` / `move` / `release` do Comer. Soltar antes da metade devolve o cobertor ao pé da cama; toque rápido faz uma leve balançada para ensinar o gesto.
3. **Juquinha dormindo** (tocar no corpo/cabeça quando coberto ou dormindo):
   - 1º toque → resmunga (`1/3`, `HMM..`), **segue dormindo**.
   - 2º toque → resmunga mais irritado (`2/3`, `PARA..`), **segue dormindo**.
   - 3º toque → acorda puto (`3/3`, `sleeping = false`, luz acende).
   - Se parar de tocar por alguns segundos sem chegar ao 3º toque, o contador zera devagar e ele volta ao ciclo de `Zzz` / sonho.

---

## Regras de jogo e anti-farm

- **Recuperação de energia:** `+2` a cada 2 minutos dormindo (`STEP_MS = 120000` em `custom/src/juquinha.c` L56–70). **Já existe no núcleo** tanto para `st->sleeping` quanto para `JQ_SCREEN_AOD`.
- **Acordar cedo demais:** se acordar (3º toque) com `energy < 50`, aplica `-10` de humor (`mood`). Com `energy >= 50`, apenas acorda puto/chateado sem penalidade extra (ou só emoção transitória `JQ_EMO_ANGRY`).
- **Ficar sem dormir:** `energy < 20` já aciona `JQ_EMO_SLEEPY` em `base_emotion()` (`juquinha.c` L36–37). Na implementação, incluir animação de bocejo e bloquear a entrada em Brincar (`PAGE_BRINCAR`) e Estudar (`PAGE_ESTUDAR`) com recusa curta (`DESCANSAR ANTES` / `SEM BRINCAR/ESTUDAR`).
- **Anti-farm (mesmo molde do Comer):**
  - Sair pelo botão Voltar ou swipe e reentrar na cena **não paga recompensa de entrada de novo** e preserva o estado atual (`sleeping`, luz, cobertor e energia acumulada).
  - Não existe bônus instantâneo por entrar/sair nem por puxar a cordinha/cobertor repetidamente: o único ganho de energia vem do relógio (`JQ_EV_TICK`, `+2 / 2 min`).
  - Se implementar um pequeno estado de sessão fora da cena (como `jq_comer_meal_t` em `jq_care_scenes.h` L129–153), ele guarda também o contador de resmungos / sono ativo para que sair no `2/3` e voltar não zere a paciência dele instantaneamente.
- **Variação de sonho:** sorteio determinístico (seed por ciclo de sono, sem repetir o anterior, igual ao `jq_food_pick`) entre `OSSO`, `BOLA` e `JABUTICABA`.

---

## Viabilidade no desenho por código atual (sem sprite pesado)

Todos os elementos novos **cabem 100% no desenho procedural existente** (`in_circle`, `in_rrect`, `fg_seg`, `fg_ring`, `fg_ellipse_n`, `text_hit_outline`), com **zero bytes novos de sprite em flash**:

| Elemento novo | Como desenhar | Custo estimado | Cabe sem sprite? |
| --- | --- | --- | --- |
| **Cordinha do abajur** | 1 segmento (`fg_seg`) + 1 círculo da bolinha (`in_circle`) + arco pontilhado de destaque (`fg_ring`) | ~10 linhas C, 0 B de flash | Sim |
| **Apagar o abajur real** | Recolore apenas a região da cúpula (`x=178..214, y=95..122`) + escurece o halo quente existente em `jq_bg_luzes` | Reusa o background já em flash | Sim |
| **Cobertor arrastável** | Mesmo `in_rrect` + padrão xadrez atual (`74,96,168` / `92,116,190` + barra `255,226,140`), apenas parametrizando `y0` pelo arrasto e `messy` com seno leve | 0 B de flash | Sim |
| **Balão de sonho (nuvem)** | 5 círculos (`in_circle`) + 2 bolinhas de trilha | ~12 linhas C, 0 B de flash | Sim |
| **Ícones do sonho** | Osso (`in_rrect` + 4 `in_circle`), bola (`in_circle` + 3 fatias), jabuticaba (3 `in_circle` na paleta real `56,28,82` + brilho `190,170,232` + folha elíptica) | ~35 linhas C, 0 B de flash | Sim |
| **Rosto bocejo / resmungo** | Pequeno ajuste em `jq_face_cell()` (`mouth=1.0` no bocejo; sobrancelha `-0.9` e olho espremido no resmungo) | ~6 linhas C, 0 B de flash | Sim |

> **Alternativa caso a placa real ache pesado:** o balão de sonho e o halo do abajur podem ser pré-calculados ou limitados ao bounding box (`cx ± 28, cy ± 22`) em vez de testar em todos os pixels da tela 233×233 — mantém o mesmo visual com custo irrisório por frame.

---

## Pontos de atenção antes de qualquer código

### 1. Conflito direto com teste atual (3 toques vs 1 toque)
- **`custom/tests/test_care_scenes.c` (linhas 122–126)** testa explicitamente o comportamento antigo de 1 toque:
  ```c
  /* Dormir: toque acorda e volta; esfregar nao faz nada. */
  jq_care_scene_start(&s, JQ_CARE_SCENE_DORMIR);
  assert(jq_care_scene_scrub(&s, 90) == JQ_CARE_ACT_NONE);
  assert(jq_care_scene_tap(&s) ==
         (JQ_CARE_ACT_WAKE | JQ_CARE_ACT_RETURN));
  ```
- Com a nova regra, **o 1º e o 2º toque não retornam `JQ_CARE_ACT_WAKE`** (retornam um sinal novo, ex.: `JQ_CARE_ACT_GRUMBLE`, sem acordar nem sair da cena). Só o **3º toque** acorda puto (`JQ_CARE_ACT_WAKE` + sinal de raiva/penalidade se `energy < 50`).
- **Ação necessária antes de implementar:** atualizar esse trecho em `test_care_scenes.c` e cobrir: (a) 1º e 2º toque resmungam sem acordar; (b) 3º toque acorda puto; (c) acordar com energia `< 50` tira 10 de humor e com `>= 50` não tira.

### 2. Outros testes e pontos que precisam de cuidado
- **`custom/tests/test_care.c` (linhas 22–25):** valida que `JQ_EV_SLEEP` alterna `st.sleeping` (`true` → `false`). Se a penalidade `-10` de humor for aplicada por um evento separado (ex.: `JQ_EV_WAKE_ANGRY`, no mesmo estilo que `JQ_EV_BITE` e `JQ_EV_BELLYACHE` ficaram separados de `JQ_EV_FEED`!), `test_care.c` **não quebra**.
- **`custom/tests/test_juquinha.c` (linhas 63–66):** valida `+energia` em `JQ_SCREEN_AOD` via `JQ_EV_TICK` (`600000 ms`). Continua verde sem mudanças.
- **`custom/tests/test_status.c` (linha 222):** testa `jq_boot_decide(..., JQ_PAGE_DORMIR, ...) == JQ_BOOT_NONE`. Continua verde sem mudanças.
- **`custom/src/muse_pixel_juquinha_v3.c` (linhas 5399–5406) — taxa de 12,5 fps:** hoje **`PAGE_DORMIR` não está na lista `JQ_REDRAW_KIND_ANIMATED`** (cai em `JQ_REDRAW_KIND_PARTIAL`). Para arrastar o cobertor e puxar a cordinha sem deixar rastro na tela — exatamente como aconteceu no Comer — `PAGE_DORMIR` precisará entrar em `JQ_REDRAW_KIND_ANIMATED` (`bucket = s_t / 0.08f`, teto de 12,5 fps).
- **Recusa de Brincar/Estudar:** em `muse_pixel_juquinha_v3.c` (linhas 1784–1795), `PAGE_CUIDAR` já bloqueia outras ações quando `s_jq.sleeping`, mas ainda não verifica `energy < 20` com o Juquinha acordado.
