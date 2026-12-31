# Mockup — Cena **Comer** (Juquinha Gadget / Caramelo Virtual)

> Gerado direto com os ativos reais do commit `cfdf795` (`kitchen_pixel`, `food_pixel`, `jq_dog_neutro` / `ouvindo` / `triste`, `jq_face_cell` e fonte 3×5 em [`muse_pixel_juquinha_v3.c`](../../../custom/src/muse_pixel_juquinha_v3.c) e [`juquinha_art_v2.h`](../../../assets/juquinha_art_v2.h)), na grade lógica **233×233** ampliada 2× para **466×466 AMOLED redondo**. Nenhum arquivo de código do repositório foi alterado.

## Prancha geral (9 estados + cardápio completo)

![Prancha completa da cena Comer com 9 estados e as 6 comidas em rodízio](./mockup_comer_prancha.png)

## Destaque — Recusa (`fome > 90`) → Dor de barriga (`saúde −10`)

![Comparativo lado a lado da recusa acima de 90 e da dor de barriga com saúde -10](./mockup_comer_destaque_recusa.png)

## Telas individuais (466×466)

| 1. Parado | 2. Arrastando | 3. Mordendo |
| :---: | :---: | :---: |
| ![Estado 1: Parado](./01_parado.png) | ![Estado 2: Arrastando](./02_arrastando.png) | ![Estado 3: Mordendo](./03_mordendo.png) |
| **4. Satisfeito** | **5. Recusa (`> 90`)** | **6. Dor de barriga (`−10 saúde`)** |
| ![Estado 4: Satisfeito](./04_satisfeito.png) | ![Estado 5: Recusa](./05_recusa_cheio.png) | ![Estado 6: Dor de barriga](./06_dor_de_barriga.png) |
| **7. Café + Favorito** | **8. Janta à noite** | **9. Puto fazendo charme** |
| ![Estado 7: Café + Favorito](./07_variacao_cafe_favorito.png) | ![Estado 8: Janta à noite](./08_variacao_janta.png) | ![Estado 9: Puto fazendo charme](./09_variacao_puto_charme.png) |

---

## Explicação curta dos estados

| # | Estado | O que acontece na tela |
|---|---|---|
| 1 | **Parado** | Mesma cozinha pixel atual. Juquinha atrás da tigela azul na toalha xadrez, com **3 pratos embaixo** (no exemplo, Trio A: `TORTA ★`, `JABUTICABA`, `COXINHA`). No topo: título, dica curta, 4 bolinhas de bocada, barra de saciedade com **risco branco no 90** e valor numérico à esquerda da janela. |
| 2 | **Arrastando** | O prato de origem vira contorno tracejado; a comida segue o dedo com arco guia e anel de toque. Juquinha levanta a orelha (`jq_dog_ouvindo`), **segue a comida com os olhos** (`gaze_x`/`gaze_y` de [`jq_face.h`](../../../custom/include/jq_face.h#L15-L16)) e abre o alvo dourado tracejado na boca. |
| 3 | **Mordendo** | Ao soltar na boca: cabeça abaixa, olhos `^^`, bochechas estufadas mastigando, **entalhe real de mordida** (`FOOD_BITE`), migalhas voando e caindo na toalha, corações, balão **`NHAC!`** com som `JQ_SND_NHAC` e **vibração leve (~45 ms**, igual ao toque de fidget em [`jq_haptic.h`](../../../custom/include/jq_haptic.h#L9)). Barra sobe **`+11`** na hora. |
| 4 | **Satisfeito** | 4/4 bocadas douradas (`+44` no total). Expressão feliz, estrelinhas e corações. Os 3 pratos ficam esmaecidos e surge **`JA PAGO`**: sair e reentrar não paga recompensa de novo (anti-farm). |
| 5 | **Recusa (`> 90`)** | Acima do risco branco de 90 na barra (que fica vermelha): ao arrastar comida perto da boca, Juquinha **vira a cara** para o lado, fecha o olho de birra, **levanta a patinha** barrando a comida com um **`X` vermelho**, diz **`CHEIO!`** e mostra o aviso **`INSISTE: -10`**. |
| 6 | **Dor de barriga** | Se o usuário **insistir** depois da recusa: vinheta vermelha na borda AMOLED, Juquinha encolhido e esverdeado com **olhos `><`**, gotas de suor, vaporzinho de enjoo, raios de ronco na barriga, balão **`AI!`**, pílula **`-10 SAUDE`** abaixo da tigela e **vibração mais forte (~100 ms**, mesma faixa de `JQ_FG_DIZZY`/`JQ_FG_ANGRY`). |
| 7 | **Café + Favorito** | Mesma cozinha com luz dourada de manhã na janela + canequinha de café soltando vapor. **Trio B** (`BOLO DE CENOURA ★`, `MELANCIA`, `SANDUICHE`) mostra as outras 3 comidas do cardápio. O **prato favorito do dia** ganha aro dourado, estrelinha e reação animada (`FAV!`). |
| 8 | **Janta à noite** | Mesma cozinha em paleta noturna: lua crescente e estrelas na janela, tom frio nos cantos e cone quente sobre a mesa e o Juquinha. **Trio C** (`SANDUICHE`, `JABUTICABA`, `MELANCIA`) ilustra o rodízio livre entre as 6 comidas sem repetir seguido. |
| 9 | **Puto fazendo charme** | Quando o humor está bravo (`JQ_EMO_ANGRY`) antes de comer: orelha baixa (`jq_dog_triste`), sobrancelha fechada, `💢`, olhar desviado para o alto, **`HMPH..`** e bochecha rosada entregando o charme. Ao oferecer com calma (ex.: prato favorito), ele cede e come. |

## Gesto e regras

- **Gesto principal:** arrastar 1 das 3 comidas de baixo até a boca/tigela. Soltar longe devolve a comida ao prato sem gastar bocada. Toque rápido sem arrastar pode dar uma "balançadinha" no prato para ensinar o arrasto.
- **Rodízio sem perda:** as 3 vagas sorteiam entre **todas as 6 comidas** (`TORTA`, `JABUTICABA`, `BOLO DE CENOURA`, `MELANCIA`, `SANDUICHE`, `COXINHA`), nunca repetindo a mesma sequência seguida.
- **Recompensa:** **`+11` de fome (`satiety`) por bocada** (4 bocadas = `+44`).
- **Limite / Recusa:** em `satiety > 90`, recusa a comida virando a cara. Insistir aplica **`saúde −10`**.
- **Anti-farm:** sair e entrar na cena não paga recompensa de novo (nem repete bônus do prato favorito / humor) enquanto a janela de recompensa já estiver marcada.
- **Taxa de quadros:** modo animado **`JQ_REDRAW_KIND_ANIMATED` (12,5 fps)** — hoje em [`muse_pixel_juquinha_v3.c`](../../../custom/src/muse_pixel_juquinha_v3.c#L5074-L5080), `PAGE_COMER` cai em `PARTIAL` e precisará entrar na lista de `ANIMATED`.
- **Máximo de 3 opções de toque por cena:** as 3 opções interativas da cena são exatamente os **3 pratos de comida** (a seta `←` em `(116, 215)` é apenas o botão padrão de voltar das cenas).

## Pontos de atenção nos testes atuais (antes de mexer em código)

Nenhum teste foi alterado agora. Quando o mockup for aprovado e partirmos para o patch, há **3 pontos** que esbarram nas asserções atuais:

1. **`+11` por mordida vs. `JQ_EV_FEED` (+45):** em [`test_juquinha.c`](../../../custom/tests/test_juquinha.c#L37-L42), `JQ_EV_FEED` parte de `satiety = 10` e espera `satiety > 50` de uma vez só. Se mudarmos `JQ_EV_FEED` direto para `+11`, esse teste falha (`21 > 50`). Caminho limpo sem quebrar: manter `JQ_EV_FEED` para compatibilidade ou criar um evento/helper de mordida (`+11`) e decidir se quer ajustar `test_juquinha.c`.
2. **Fluxo de 4 bocadas + anti-farm em [`test_care_scenes.c`](../../../custom/tests/test_care_scenes.c#L9-L21):** hoje o teste espera `JQ_CARE_ACT_BITE` nas bocadas 1–3 e `JQ_CARE_ACT_BITE | JQ_CARE_ACT_REWARD` só na 4ª bocada. Se cada mordida já aplicar `+11` na hora (e a 4ª concluir com anti-farm), precisaremos alinhar o contrato de `jq_care_scene_tap` / `drag_release` e do teste. Além disso, [`test_care_scenes.c`](../../../custom/tests/test_care_scenes.c#L127-L129) valida que reentrar zera `done`/`rewarded` (usando `JQ_CARE_SCENE_SAUDE`); o anti-farm do Comer precisa ficar **fora** do reset simples de entrada (ou por cooldown/relógio).
3. **Recusa `> 90` / dor de barriga `−10` / prato favorito / período do dia:** são estados novos na cena (não quebram testes existentes, só exigem casos novos em `test_care_scenes.c`).
4. **Detalhe de texto na fonte 3×5:** a função `glyph()` em [`muse_pixel_juquinha_v3.c`](../../../custom/src/muse_pixel_juquinha_v3.c#L453-L533) não tem `=` nem acentos (`Ç`, `Ã`, `É`, `Ó`, `Í`), por isso os rótulos na tela seguem o padrão ASCII do projeto (`SAUDE`, `SANDUICHE`, `CAFE`, `INSISTE: -10`).

## Decisões para validar antes do patch

1. O enquadramento (tigela central + 3 pratos embaixo + barra com risco no 90) está aprovado?
2. A **Recusa** e a **Dor de barriga** ficaram fortes e claras o suficiente?
3. Para o `+11` por mordida: prefere **evento separado por mordida** (mantendo `JQ_EV_FEED` = +45 intacto no `test_juquinha.c`) ou atualizar `JQ_EV_FEED`?
4. Para o **anti-farm**: quer janela por **tempo** (ex.: cooldown em segundos/minutos) ou só **1 recompensa paga até a fome cair / sair do limite**?
