# custom/ — código do Juquinha

Fase 0 (24/12/2026, sem placa): o núcleo portátil já nasceu e roda.

- `include/juquinha.h` + `src/juquinha.c` — C11 puro, sem ESP-IDF/LVGL,
  sem alocação dinâmica:
  - **Personalidade/emoções**: necessidades (fome, energia, afeto, humor
    −100..100) que decaem com o tempo; eventos de carinho, comida,
    brincar, bronca, bobagem (sarcasmo), abandono (choro); emoção de
    fundo por necessidade/hora (sono à noite, fome, choro sem afeto,
    puto/sarcástico/feliz por humor). `jq_tone_hint()` devolve o tom pra
    IA responder no mesmo clima.
  - **8 telas aprovadas**: Home/Pet, Escuta, Navegação, Agenda,
    Luzes/Casa, Clima, Respondendo, AOD. Swipe circula pelas 7 páginas
    (AOD é repouso, não página); wake word leva pra Escuta, resposta
    pra Respondendo, fim volta pra Home.
  - **Lip-sync PT**: envelope de volume com ataque rápido/relaxamento
    lento, 4 visemas (fechada, entreaberta, aberta, redonda ô/u por
    queda suave), visema mínimo de 45 ms pra não tremer.
  - **AOD anti burn-in**: deslocamento da face em quadradinho de 5×5 px,
    um passo por minuto; dormindo no AOD recarrega energia.
- `tests/test_juquinha.c` — testes com gcc (todos passando).
- `tests/demo_dia.c` — "um dia na vida" no terminal.

Rodar:

```sh
gcc -std=c11 -Wall -Wextra -Werror -Iinclude \
  src/juquinha.c tests/test_juquinha.c -o /tmp/test_juquinha && /tmp/test_juquinha
```

## Simulador do SDK

`sdk/esp32/simulator/` compila neste Linux (CMake + Make; baixa SDL
2.32.10 e LVGL 9.6.0 pinados). Painel da nossa placa:
`MUSE_SIM_BOARD=w175` (466 redondo). Build em `../build-sim/`
(fora do git; `/tmp` aqui tem só 512 MB e estourou no link).

Próximo passo de integração: o SDK troca o avatar por
`components/muse/avatar/muse_pixel.c` quando o arquivo existe
(hook `muse_pixel_cell_rgb565`). É aí que o sprite caramelo entra,
consumindo o estado deste núcleo. Antes disso, desenhar o sprite
8-bit (frames por emoção + visemas) em `../assets/`.

## Sprite v1 + simulador (24/12/2026 noite)

- `../assets/gen_sprite.py` desenha por codigo (PIL) 11 frames 64x64:
  neutro/feliz (Home pomar: jabuticabeira, casinha, plaquinha 9:41),
  ouvindo + falando com 4 visemas (escritorio), sono (noite), puto,
  sarcastico, choro. Saidas: PNGs, `juquinha_sheet.png`,
  `juquinha_frames.h` (RGB565).
- `src/muse_pixel_juquinha.c` — renderer do hook `muse_pixel` do SDK,
  ligado ao nucleo: modo do SDK vira evento (wake/reply/bronca),
  emocao do nucleo escolhe o frame, lip-sync escolhe o visema.
- `install_avatar.sh` copia renderer+nucleo+frames pra
  `sdk/esp32/components/muse/avatar/` (sdk/ fora do git).
- Screenshots reais do simulador w175 (466x466): `sim-home-juquinha.png`,
  `sim-escuta-juquinha.png`, `sim-falando-juquinha.png`. O avatar ocupa
  um quadrado de 256px na Home do SDK (layout padrao) — tela cheia
  redonda e trabalho de UI propria, fase seguinte.

## UI fullscreen redonda + arte v2 (25/12/2026)

Ti julgou o sprite v1 ("esperava melhor desenhado") e exigiu tela redonda
toda preenchida. Entregue:

- `../assets/gen_art_v2.py` — arte desenhada em supersample 4x (gradientes,
  sombreamento), reduzida pra cenas 233x233 indexadas 256 cores (x2 = 466)
  e sprite caramelo 140x140 com 12 expressoes (neutro, feliz, piscando,
  ouvindo orelha em pe, 4 visemas, puto, sarcastico, choro, sono).
  Cenas: Home pomar (jabuticabeira, casinha, plaquinha 15:30, placa nome),
  Escuta escritorio (luminaria, estante, laptop, balao, waveform),
  Respondendo (balao, notas, waveform). Saida `../assets/juquinha_art_v2.h`
  (~1,2 MB texto; binario ~430 KB: 3 cenas + 12 sprites indexados).
- `src/muse_pixel_juquinha_v2.c` — renderer fullscreen: compoe cena+sprite
  por pixel em `muse_pixel_scale`, sem framebuffer proprio. Respiro (bob),
  piscar, lip-sync, emocao do nucleo escolhe frame, modo SDK manda na tela
  (listening=Escuta, speaking=Respondendo, fim=Home).
- `install_fullscreen.sh` — instala renderer+arte e aplica patches
  idempotentes no SDK (marcador JUQUINHA_FULLSCREEN): geometria da Home
  com canvas 466 centrado, botoes/dots fora da tela, chrome invisivel
  (opa 0), swipe vertical na face -> `juquinha_ui_swipe()` circula
  Home/Escuta/Respondendo. Swipe horizontal continua Status/Settings.
- Screenshots reais simulador w175 466x466: `sim-v2-home.png`,
  `sim-v2-escuta.png`, `sim-v2-falando.png` (+ `-redonda` com mascara
  circular, como o AMOLED mostra; o framebuffer do sim e quadrado).

Limites honestos: relogio da plaquinha e textos dos baloes sao estaticos na
arte (legenda/estado do SDK ficam invisiveis com o chrome); proxima fase e
overlay LVGL com relogio/caption reais sobre a cena. Telas restantes
(Navegacao, Agenda, Luzes, Clima, AOD) ainda nao desenhadas na v2.

## v3 — grillme rodada 2 (25/12/2026)

Decisoes do Ti: cenario acompanha o externo (dia/noite/chuva), sem placas
estaticas, AOD com efeito ao acionar, relogio/legenda reais, navegacao por
atalhos tocaveis, conteudo so quando pronto.

- `../assets/gen_art_v3.py` — Home pomar dia/noite/chuva (sol/lua/estrelas,
  janela acesa a noite, pocinhas na chuva; SEM plaquinha/placa de nome),
  Clima estilo mockup (plaquinha 28C/umidade = placeholder de dados),
  Agenda (calendario), Luzes (sala a noite). Saida `juquinha_art_v3.h`.
- `src/muse_pixel_juquinha_v3.c` — renderer: chuva e vaga-lumes animados
  por codigo; relogio real em pilula (fonte pixel 3x5, hora do sistema;
  fora de Clima/Agenda pra nao sobrepor titulo/calendario); legenda real
  em Respondendo/Escuta (`JQ_SIM_CAPTION` no simulador); atalhos
  vaga-lume Agenda/Luzes/Clima na Home + lua (AOD) + voltar nas
  subpaginas via `juquinha_ui_tap()` (patch JUQUINHA_V3_TAP em muse_ui.c);
  swipe vertical virou reserva. Ambiente: hora manda dia/noite; chuva
  entra com a fonte de clima (override `JQ_SIM_ENV` no simulador).
- **AOD**: preto AMOLED, so face recortada + relogio ambar + JUQUINHA,
  expressao sono/neutro/feliz por hora/emocao, anti burn-in do nucleo,
  transicao fade+zoom 0.6s ao acionar e fade ao voltar. Simulador:
  tecla **S** (sleep) ou **F7** (off) aciona, clique/toque sai; na placa,
  botao fisico (mode OFF) ou toque na lua da Home.
- `install_v3.sh` — instala tudo (idempotente, roda o fullscreen antes).
- Screenshots reais 466x466: `sim-v3-aod`, `sim-v3-aod-transicao`,
  `sim-v3-home-dia/noite/chuva`, `sim-v3-clima`, `sim-v3-agenda`,
  `sim-v3-luzes`, `sim-v3-respondendo` (+ `-redonda`).
  Overrides deterministicos: `JQ_SIM_PAGE/ENV/TIME/CAPTION/AOD_ANIM`
  com `MUSE_SIM_BOARD=w175`.

Limites honestos: dados do Clima (28C/umidade) e do calendario sao
placeholder da arte ate ligar fonte real; chuva ainda nao vem de API;
legenda real depende do texto do turno chegar ao renderer (hoje env/
padrao); relogio na placa depende de RTC/NTP do firmware.

## Weather Open-Meteo (25/12/2026)

Ti pediu a parte da API de weather. Fonte: Open-Meteo, gratis sem chave,
coordenadas em `include/weather_local.h` (gitignorado), JSON ~630 bytes, atualiza a cada 15 min.

- `include/weather.h` + `src/weather.c` — parser minimo sem alocacao
  (so objeto `current`), WMO -> condicao/texto PT, cache TTL 15 min com
  fallback offline ate 6 h (stale) e invalidacao depois.
- Renderer v3 busca de verdade no desktop (curl, no maximo 1x/15 min);
  chuva real liga a Home chuva, `is_day` manda dia/noite, tela Clima
  mostra temp/condicao/umidade/vento reais na plaquinha (arte sem
  valores baked; sem rede mostra SEM REDE, dado velho ganha pontinho
  ambar). Override: `JQ_SIM_WEATHER_FILE=arquivo.json`.
- `tests/test_weather.c` — 26 verificacoes (exemplos + `--live`).
- Placa: mesmo parser/cache, transporte esp_http_client HTTPS em task
  separada. Detalhe e limites em `../docs/weather.md`.
- Screenshots reais: `sim-v3-clima-real`, `sim-v3-home-real` (dado ao
  vivo) e `sim-v3-home-chuva-api`/`sim-v3-clima-chuva-api` (JSON de
  chuva via override, provando a troca de cenario).

## Fidgets V1 (25/12/2026, mockups aprovados pelo Ti)

Ti aprovou desenvolver com o visual o mais próximo possível dos mockups
(`../mockups-fidgets/08` menu, `02` bolha, `03` apertar), branco em linha
sobre preto AMOLED. Plano em `../docs/fidgets-plano.md`.

- `include/fidget.h` + `src/fidget.c` — núcleo portátil testável: grade
  hexagonal de 39 bolhas (estoura no toque/arrastar, reinfla em ~2,6 s,
  contador discreto de sessão, evento de calma a cada 25), apertar com
  deformação spring, irritação que sobe apertando repetido (puto +
  reclamação) e carinho que amolece (feliz). Timeout 2 min sem tocar.
- Renderer v3: atalho vaga-lume FIDGETS novo na Home (4 atalhos), página
  Fidgets pentágono igual ao mockup 08 (bolha+apertar ativos;
  spinner/violão/catraca cinza "EM BREVE", sem ação), bolha cheia/
  estourada amarrotada com raios no estouro, face em linha deformável
  com careta, balão "ô, sô!", olho meio fechado e coração no carinho.
- Toque completo pressionar/arrastar/soltar: patch
  `JUQUINHA_FIDGET_TOUCH` no `muse_ui.c` (LV_EVENT_PRESSED/PRESSING/
  RELEASED/PRESS_LOST no canvas) chamando `juquinha_ui_touch`; o tap
  antigo vira fallback sem disparo duplo. Wake word/botão interrompem
  via mode; 2 min sem tocar cai pro AOD. Personalidade: carinho/calma
  viram `JQ_EV_PET`, puto vira `JQ_EV_SCOLD`.
- `tests/test_fidget.c` — hit-test, arrastar em sequência, reinflar,
  deformação volta a zero, puto repetido, carinho, timeout. Rodar:
  `gcc -std=c11 -Wall -Wextra -Werror -Iinclude src/fidget.c
  tests/test_fidget.c -o /tmp/test_fidget && /tmp/test_fidget`
- Screenshots reais do simulador w175: `sim-fidget-menu`,
  `sim-fidget-bolha`, `sim-fidget-bolha-estourada`, `sim-fidget-apertar`
  (careta), `sim-fidget-apertar-puto`, `sim-fidget-apertar-feliz`,
  `sim-fidget-home` (+ `-redonda`). Overrides:
  `JQ_SIM_PAGE=fidgets|bolha|apertar`,
  `JQ_SIM_FIDGET=estourada|careta|puto|feliz`.
- Limites honestos: sem som de pop ainda (núcleo emite o evento, falta
  ligar no caminho de som do SDK); toque contínuo provado no simulador
  (mouse), na placa depende do controlador touch da 1.75; fonte pixel
  3x5 é mais grossa que a dos mockups; sem vibração (placa não tem
  motor). Push pro GitHub só com o Ti mandando.

## Fidgets V2 — spinner, violão, catraca (25/12/2026)

Requisitos do Ti: "Spinner tem q ter inércia ser bem parecido com o
real, corda de violão tem q ter efeito de vibração da corda, a catraca
deve ser fluida e com boa sensação ao passar pelo pino" + "se estiver
girando e colocar o dedo sobre ele, tem que parar igual ao real".

- **Spinner**: arrastar impõe a velocidade do dedo (EMA), soltar mantém
  girando com atrito viscoso lento (tau 14 s) + atrito seco pequeno —
  flick forte gira muitos segundos e morre aos poucos. Dedo em cima
  girando **freia com atrito forte** (tau ~150 ms: de 20 rad/s pra
  <1 em ~0,5 s, avançando um pouco, sem tranco seco); arrastar junto
  retoma acompanhando o dedo. Rastro fantasma pela velocidade,
  rolamentos com bolinhas girando.
- **Violão**: 6 cordas mi lá ré sol si mi (espessura decrescente),
  toque direto ou cruzar a corda = pluck com força pela velocidade do
  dedo; atravessar todas = rasqueado. Vibração visual amortecida
  (fundamental + harmônico, barriga no meio, pontas presas, eco cinza,
  tau ~0,85 s). Evento `JQ_FG_NOTE` + `notes_mask` + frequências reais
  (`jq_string_freq_hz`) prontos pro som quando ligar no SDK. Correção
  do Ti (25/12): cordas centradas (71..161, centro 116) sobre a boca
  circular do violão (roseta em anéis, pestana/cavalete), sem doguinho.
- **Catraca**: giro fluido seguindo o dedo, inércia curta (tau 1,6 s +
  atrito dos dentes), 24 dentes com perfil de rampa/queda, lingueta
  com mola que sobe a rampa e cai com snap/overshoot a cada dente
  (evento `JQ_FG_TEC`, giro rápido vira `JQ_FG_BUZZ`), "TEC" +
  faisquinhas no contato. Correção do Ti (25/12): sem doguinho nos
  fidgets (menu, spinner, violão, catraca, bolha) — só a animação;
  centro do spinner vira tampa de rolamento e o da catraca cubo com
  raios. Exceção: Apertar o Juquinha, que é a própria face.
- Menu Fidgets: os 5 ativos (saiu o "EM BREVE"). Timeout 2 min → AOD,
  wake word/botão interrompem, voltar pra página Fidgets.
- Testes novos em `tests/test_fidget.c`: flick + decaimento lento +
  parada eventual, **freio do dedo** (não para seco, <1 rad/s em
  ~0,5 s, retoma arrastando), rasqueado nas 6 cordas, onda com pontas
  presas e amortecimento, tec por dente (~12 em meia volta), zumbido
  e parada da catraca. Rodar com `-lm`.
- Screenshots reais: `sim-fidget-menu`, `sim-fidget-spinner` (giro),
  `sim-fidget-violao` (rasqueado vibrando), `sim-fidget-catraca` (tec)
  (+ `-redonda`). Overrides: `JQ_SIM_PAGE=spinner|violao|catraca`,
  `JQ_SIM_FIDGET=giro|corda|tec` (usar `JQ_SIM_ENV=dia` na captura pra
  não esperar o curl do weather).
- Limites honestos: sem som ainda (nota/tec são eventos do núcleo com
  frequência/ritmo prontos; falta ligar no caminho de som do SDK);
  toque contínuo provado no simulador, na placa depende do touch da
  1.75; sem vibração (placa não tem motor) — a "sensação" é visual +
  física. Push pro GitHub só com o Ti mandando.

## Fidget bolinha solta (25/12/2026)

Pedido do Ti: bolinha solta com sensor de movimento, batendo nos
cantos da tela e rebatendo até perder a velocidade. Mockup primeiro
(`../mockups-fidgets/09-bolinha.png`), aprovado o visual branco sobre
preto sem doguinho.

- Núcleo (`jq_ball_*`): física 2D em subpassos (bolinha rápida não
  atravessa a parede), gravidade/inclinação via `jq_ball_set_tilt()`,
  impulso via `jq_ball_shake()`, colisão com a arena circular,
  restituição 0,82 + atrito de parede (forte no quique, quase livre
  rolando encostada — senão para na rampa) + atrito de rolamento;
  repouso só perto do ponto mais baixo, acorda ao inclinar. Rastro
  fantasma amostrado a cada ~24 ms, evento `JQ_FG_BOUNCE` + impacto.
- Simulador: arrastar inclina a "mesa" (gravidade segue o
  deslocamento do dedo, soltar volta ao normal), arrastar
  rápido/chacoalhar empurra a bolinha. Menu Fidgets em hexágono com
  6 atalhos (bolinha embaixo, ícone arena+bolinha+rastro).
- Screenshot real: `sim-fidget-bolinha` (rebatendo na borda com
  rastro) e `sim-fidget-menu` novo (+ `-redonda`). Overrides:
  `JQ_SIM_PAGE=bolinha`, `JQ_SIM_FIDGET=bolinha`.
- Testes: queda com quique, nunca sai da arena, perde velocidade e
  repousa no fundo, inclinação acorda e rola pro lado, chacoalhar
  volta a quicar, arrastar inclina/soltar normaliza, quique devolve
  menos velocidade que a chegada (energia).
- Limite honesto: **na placa depende do IMU** da Waveshare 1.75
  (acelerômetro/giroscópio na ficha) — confirmar com a placa na mão e
  ligar a leitura em `jq_ball_set_tilt()`/`jq_ball_shake()`; até lá a
  sensação real de inclinar o aparelho não está provada. Som do
  quique ainda é evento do núcleo. Push só com o Ti mandando.

## Fidget labirinto circular (25/12/2026)

Pedido do Ti com foto de referência: anéis concêntricos luminosos sobre
preto, bolinha rolando pelos corredores até o centro, inclinar move.
Mockup primeiro (`../mockups-fidgets/10-labirinto.png`).

- Núcleo (`jq_maze_*`): 5 paredes (82 fechada + 66/50/34/18 com
  abertura), colisão radial + quina nas pontas da abertura, quique
  curto, subpassos; centro = `JQ_FG_WIN` + comemoração 1,8 s + nível
  e labirinto novo (variação por seed). Inclinação via
  `jq_maze_set_tilt()`.
- Simulador: arrastar inclina a mesa. Menu em grade 3+3+1, 7 atalhos.
  Screenshot `sim-fidget-labirinto` (+ `-redonda`), menu novo.
  Overrides: `JQ_SIM_PAGE=labirinto`, `JQ_SIM_FIDGET=labirinto`.
- Testes: parede segura (não passa nem sai), abertura deixa passar,
  inclinação move, centro comemora e gera variação.
- Limite honesto: **na placa depende do IMU** da Waveshare 1.75 —
  confirmar com a placa na mão. Push só com o Ti mandando.

## Tela limpa + swipe voltar (25/12/2026, noite — pedido do Ti)

- Dentro de cada fidget (e no menu): **sem hora, sem título, sem seta**
  — só a animação centrada no aro (centro lógico 116,116; spinner,
  catraca, bolinha e labirinto subiram do centro deslocado pelo
  header, violão com boca centrada, face do Apertar centrada).
  Saíram também contador da bolha e rótulo de nível do labirinto.
- **Voltar = swipe esquerda→direita** a partir da borda esquerda
  (detector testável `jq_swipe_back_*` no núcleo: começa a ≤40 do
  aro, arrasta ≥64 pra direita, quase horizontal, ≤1,2 s; dispara
  uma vez). Vale em todos os fidgets (→ menu), no menu e nas
  subpáginas agenda/luzes/clima (→ Home). Começar na borda não
  briga com arrastar do spinner/violão/bolinha/labirinto.
- Testes de swipe em `tests/test_fidget.c` (dispara 1x, meio da tela
  não volta, vertical/curto/esquerda/lento não voltam, soltar longe
  completa). Screenshots refeitos de todos os fidgets + menu.
- Labirinto + estes ajustes aguardam aprovação única do Ti pra push.

## Fidget zíper (27/12/2026)

Ti escolheu continuar o app no simulador; dos 6 fidgets novos do
preview de 26/12 (molécula, balõezinhos, zíper, engrenagem,
pontinhos, carinha), o zíper entrou primeiro por ser só toque (sem
depender de IMU), tátil e anti-celular. Aguardando o julgamento dele
no screenshot — favorito ainda não declarado.

- Núcleo (`jq_zipper_*`): trilho vertical centrado no aro, cursor no
  topo = fechado; **puxar pra baixo abre** (acima do cursor as fitas
  se separam em V com os dentes presos nelas, abaixo os dentes
  continuam intercalados), **pra cima fecha**. Pegar no cursor/
  puxador ou no trilho arrasta relativo (offset guardado: nunca
  teleporta), clamp nos extremos, evento `JQ_FG_ZIP` por dente
  cruzado com contagem (`last_tec_count`/`tec_total`, 18 dentes de
  fechado a aberto; ~4 puxadas cheias viram `JQ_FG_CALM`). Soltar
  mantém a posição, só com assentamento curtinho (≤ meio dente,
  ~80 ms) pro dente mais próximo.
- Renderer v3: página do zíper branca em linha sobre preto AMOLED,
  tela limpa (sem hora/título/seta), fitas com costura tracejada,
  cursor com janela + argola + puxador com furo, risquinhos no tec
  recente. Menu Fidgets com 8 atalhos (grade 3+3+2, labirinto e
  zíper embaixo). Swipe voltar da borda esquerda continua com
  prioridade e não briga com o arrastar (zona de pegar fica no
  centro, longe da borda). Timeout 2 min → AOD, como os outros.
- Testes novos em `tests/test_fidget.c`: pegar/arrastar relativo sem
  teletransporte (trilho e puxador), toque longe não pega, clamp nos
  dois extremos, fração de abertura, inverter direção fecha, tec por
  dente com contagem nos dois sentidos, soltar mantém (assentamento
  ≤ meio dente e para), swipe voltar não dispara arrastando no centro
  e dispara da borda sem mexer no zíper.
- Screenshots reais 466×466: `sim-fidget-ziper` (meio aberto) e
  `sim-fidget-menu` novo com 8 itens (+ `-redonda`). Overrides:
  `JQ_SIM_PAGE=ziper`, `JQ_SIM_FIDGET=ziper` (meio aberto).
- Limites honestos: som do tec ainda é evento do núcleo
  (`JQ_FG_ZIP` com contagem pronta; falta ligar no caminho de som do
  SDK); toque contínuo provado só no simulador (mouse), na placa
  depende do touch da 1.75; sem vibração (placa não tem motor) — a
  sensação é visual + física. Não depende de IMU. Push pro GitHub só
  com o Ti mandando.

## Bolinha pegada e arremessada (27/12/2026)

Pedido do Ti: arrastar a bolinha com o dedo e ela ficar batendo na
tela com a inércia do arremesso, além do acelerômetro.

- Tocar na bolinha (raio generoso de 32 lógicos, fora da faixa do
  swipe voltar) **pega** ela: física pausa na mão, arrastar move com
  offset (sem teletransporte), presa dentro da arena, anel externo
  acende pra mostrar a pegada e o rastro acompanha.
- **Soltar arremessa** com a velocidade do dedo (média móvel do
  gesto): ela sai com inércia, bate na parede circular, rebate
  perdendo energia e repousa no fundo, igual ao impulso do
  chacoalhar. Segurar parado antes de soltar mata o embalo — solta
  devagar e ela só cai com a gravidade.
- Tocar longe da bolinha continua inclinando a "mesa" (simula o IMU
  no simulador); na placa, a gravidade do acelerômetro fica valendo
  durante e depois da pegada (soltar não reseta a inclinação).
- Testes novos: pegar/arrastar sem inclinar, clamp na arena,
  arremesso com velocidade e quique depois, soltar devagar só cai,
  faixa do swipe voltar não pega. Screenshot real:
  `sim-fidget-bolinha-pegada` (+ `-redonda`), override
  `JQ_SIM_PAGE=bolinha JQ_SIM_FIDGET=pegada`.
- Limites honestos: toque provado só no simulador; leitura real do
  acelerômetro ainda depende da placa na mão. Push só com o Ti
  mandando.

## Visual traço branco no preto nos fidgets (27/12/2026)

Ti mandou um reel de referência e pediu os fidgets nesse visual:
branco puro sobre preto puro, traço fino/pontilhado, moldura circular
fina perto da borda, sem cenário/cor/texto. Aplicado no renderer v3
(só desenho; física/gestos intactos — bolinha com pegar/arremessar e
zíper abrindo/fechando iguais):

- Moldura circular fina (raio lógico 108) em todos os fidgets e no menu.
- Bolha: só contorno fino + pontinho; estourada amarrotada em linha
  fina com miolo pontilhado; sem sombra/brilho.
- Apertar: face do Juquinha mantida reconhecível, só ganhou a moldura.
- Spinner: sem órbita/faísca/preenchimento; contorno fino, rolamentos
  em linha, bolinhas pontinhos, rastro só contorno esmaecido.
- Violão: boca/roseta pontilhada em linha fina, cordas finas vibrando
  com eco pontilhado, sem rótulo de nota.
- Catraca: roda/cubo/lingueta só contorno fino, sem órbita nem "TEC".
- Bolinha: arena e bolinha em linha fina + pontinho, rastro pontilhado
  esmaecido, sem órbita/faísca/sombra; anel da pegada fino.
- Labirinto: anéis finos sem glow, bolinha contorno + pontinho, sem
  "CHEGOU!".
- Zíper: igual à referência — duas fileiras de tracinhos em V acima do
  cursor, intercalados abaixo, cursor quadradinho pequeno com
  janelinha, argola e lingueta só em contorno; sem fita/costura/sombra.

Screenshots reais 466×466: `sim-traco-{ziper,bolinha,spinner,bolha,
violao,catraca,labirinto,apertar,fidgets}` (+ `-redonda`). Testes das
3 suítes passando. Push pro GitHub só com o Ti mandando.

## Tela toda, sem moldura (27/12/2026, julgamento do Ti)

Ti julgou os screenshots do visual traço branco: "tela toda preenchida sem
borda mediando". Moldura circular (raio 108) removida de todos os
fidgets e do menu; cada fidget expandiu até a borda da tela redonda
(branco puro/preto puro/traço fino mantidos; física/gestos iguais):

- Bolinha: anel de arena sumiu; parede da física virou a própria
  borda (raio 114), pegar/arremessar com inércia igual.
- Labirinto: anéis 112/90/68/46/24; o externo não desenha (parede =
  borda), corredores até a borda.
- Zíper: trilho y14..182, 24 dentes, V mais aberto até as bordas,
  cursor/puxador maiores.
- Spinner: lóbulos a 68 do centro com raio 40 (extensão 108).
- Violão: cordas x56..176, y24..208; boca raio 92, roseta pontilhada
  raio 103; sem pestana/cavalete (formavam caixa).
- Catraca: dentes até raio 102, cubo/raios maiores, lingueta no topo
  encostando na borda.
- Bolha: grade já encostava na borda; só saiu a moldura por cima.
- Apertar: face ampliada 1.15x encostando nas bordas, balão "ô, sô!"
  reposicionado pra não cortar; reconhecível.
- Menu: ícones espalhados até a borda, círculos raio 23, sem moldura.

Screenshots reais 466×466: `sim-traco2-{ziper,bolinha,bolha,fidgets,
spinner,violao,catraca,labirinto,apertar}` (+ `-redonda`). Testes das
3 suítes passando (números do zíper/violão no teste ajustados à nova
geometria). Push pro GitHub só com o Ti mandando.

## Efeitos de impacto/estouro + catraca em traço branco (27/12/2026, julgamento do Ti)

Ti: "A bolinha qnd bate nas paredes da um efeito, o das bolhas tem
mais efeito qnd estoura bolas não eh só bolha cheia e bolha vazia, a
catraca quero bem semelhante à da referência". Branco/preto/traço fino e
tela toda sem moldura mantidos; física aprovada intacta:

- Bolinha: no quique, squash elástico (achata contra a parede,
  estica de lado, rebound de mola), flash em arco no trecho da
  borda do contato, anel de choque e partículas em leque voando pra
  dentro — tudo proporcional à força (`last_impact` + normal da
  parede guardada no núcleo, `impact_nx/ny`), ~460 ms.
- Bolhas: estouro animado de 460 ms por bolha (relógio próprio,
  arrastar anima em sequência): afunda/amassa com miolo encolhendo,
  anel de choque expandindo, 10 partículas radiais caindo com
  gravidade, amarrotada nascendo por baixo. Reinflar virou elástico
  de 520 ms com overshoot (ease-out-back) e pontinho voltando.
- Catraca: simplificada pro essencial em traço branco — dente de serra
  (rampa longa + queda seca, ponta raio 107), um anel interno,
  cubo pequeno com ponto, lingueta simples com pivô em (196,44)
  toda dentro da tela (antes cortava na borda); saíram raios,
  pontinhos e anéis extras. Ícone do menu acompanhou.

Screenshots reais: `sim-traco3-bolinha` (impacto) + `bolinha2`,
`sim-traco3-bolha/bolha2/bolha3` (sequência do estouro),
`sim-traco3-catraca` (+ `-redonda`). Testes das 3 suítes passando
(teste do reinflar ajustado pros 520 ms + assert da normal de
impacto). Push pro GitHub só com o Ti mandando.

## Traço branco: som, Newton, bolhas livres, dino (27/12/2026)

Ti: "Implemente fiel ao desenho dele, não quero parecido, quero
igual o desenho e o efeito do fidget". Implementados os 5 itens
priorizados do catálogo local de referência, branco puro/preto puro/traço
fino, tela toda sem moldura, física aprovada intacta:

- **Som fiel** (`include/fidget_sound.h`, `src/fidget_sound.c`):
  síntese PCM int16 mono 16 kHz determinística, clique seco ASMR
  por evento, sem melodia. TEC 12 ms (ruído em banda + ressonância
  2,8 kHz), ZIP 8 ms/3,6 kHz, POP 45 ms (pitch 900→300 Hz),
  BOUNCE 20 ms/1,6 kHz com amplitude pela força, CLICK 6 ms,
  BUZZ trem de tecs a ~90 Hz/120 ms, NOTE corda dedilhada 900 ms
  na frequência real, WIN dois pops ascendentes 140 ms. Renderer
  drena os eventos do tick/toque e sintetiza; saída via hook fraco
  `juquinha_fidget_sound_pcm` (placa: ligar no `muse_audio_write`;
  simulador ainda sem saída de áudio ligada). WAVs de demonstração
  em `som-demo/` pra ouvir. Teste: `tests/test_fidget_sound.c`
  (98 checks).
- **Pêndulo de Newton**: 5 bolinhas brancas preenchidas penduradas
  por linhas finas do topo, colisão elástica entre vizinhas (uma
  entra, uma sai do outro lado), tec seco na batida proporcional
  à força, arrastar bolinha e soltar relança.
- **Bolhas livres flutuantes**: 14 círculos de contorno fino
  subindo e balançando, toque estoura (anel + partículas), outra
  nasce embaixo. Além do pop-it em grade, que ficou.
- **Figurinha sobre o disco** (frame DhWTjRmhsWq): estrelas
  esparsas, disco azul-acinzentado escuro preenchido na metade
  inferior (~48% da tela), contorno branco fino, 24 ticks por
  dentro da borda girando junto, saliência branca girando com o
  disco, dinossaurinho branco preenchido andando sobre a
  circunferência (passinhos + balancinho). Girar com o dedo roda
  com inércia curta e tec a cada tick (zumbido se rápido).

Overrides: `JQ_SIM_PAGE=menu|newton|bolhas|dino`,
`JQ_SIM_FIDGET=newton|bolhas|dino`. Screenshots reais
466×466: `sim-traco4-{menu,newton,bolhas,dino}` (+
`-redonda`; painel captura 412×412, resize como nas rodadas
anteriores). Testes: 3 suítes + som passando. Push pro GitHub só
com o Ti mandando.

Assumido por falta de frame (conferir julgando os screenshots):
movimento do disco do dino (catraca com tec por tick), bolinhas
do Newton preenchidas, amplitude do Newton contida pra caber na
tela redonda, parâmetros exatos dos sons (reels só dizem clique
seco ASMR). Faltam do catálogo: linhas com pontinhos, pontinhos
que se juntam, círculos concêntricos, vidro rachando, molécula,
engrenagem livre, mola, loading spinner, balõezinhos, flor,
grade/slider, perninhas/criar por voz, timer.

## Visual v4–v8: pomar em camadas, cuidar, memória e minijogos (27/12/2026)

Série de 5 patches integrada sobre o estado atual (12 fidgets, som,
zíper e bolinha pegada preservados):

- **v4** — pomar em camadas com ambiente animado, calendário da
  Agenda com data real (`include/jq_calendar.h`: dia da semana,
  dias do mês, hoje circulado), botões dentro do círculo.
- **v5/v6** — sprite chibi 8-bit (grade de pixels de arte), respiração
  e corações; plaquinha sem coração.
- **v7** — rosto desenhado por código com transição suave entre
  humores (`include/jq_face.h`), tela **Cuidar** (botão coração na
  Home): Comer, Banho, Brincar, Estudar, Saúde e Dormir, cada um com
  barrinha da necessidade que cuida (fome, higiene, afeto, saber,
  saúde, energia); decaimento das necessidades corrigido pra ticks
  curtos de quadro. Dormindo, só o botão Dormir (acordar) responde.
- **v8** — memória do bichinho (`include/jq_save.h`): necessidades
  persistem e o tempo fora é cobrado com teto de 1 dia. Na placa é
  NVS; no simulador, arquivo em `JQ_SIM_SAVE`. Minijogos
  (`include/jq_games.h`): **Pega a Jabuticaba** (8 frutas caindo,
  toque pra pegar) e **Continhas** (5 somas/subtrações, 3 opções);
  terminar alimenta afeto/saber no núcleo.

Ajustes da integração: overrides `JQ_SIM_PAGE=cuidar|brincar|estudar`
(jogos com seed fixa pra screenshot), rótulos com contorno escuro e
botões afastados da borda do círculo, rótulos da linha de baixo do
menu de fidgets puxados pra dentro, clima carregando mesmo com
`JQ_SIM_ENV` forçado. Testes novos: `test_calendar.c`, `test_care.c`,
`test_games.c` — 7 suítes no total, todas verdes; simulador
recompilado. Screenshots reais 466×466: `sim-v8-{home,cuidar,
brincar,estudar,clima,agenda,menu}` (+ `-redonda`).

Limites honestos: NVS e relógio real só provam na placa (no
simulador é arquivo + relógio do host); a fruta do Brincar deixa um
rastinho no refresh parcial do simulador (artefato do SDK, também
visível nos prints de referência); som dos minijogos ainda não ligado
(eventos existem no núcleo); toque contínuo e IMU seguem só provados
no simulador.

## Cenas próprias de cuidado (27/12/2026, pedido do Ti)

Comer, Banho, Saúde e Dormir ganharam tela cheia própria, no mesmo
estilo 8-bit do pomar (antes aconteciam na tela Cuidar com
texto/partículas; Brincar/Estudar já tinham os minijogos):

- **Comer** — cozinha de fundo (azulejo, janela, armário, prateleira
  com potinhos, fogão com panela soltando vapor, geladeira) e
  **cardápio variado** (pedido do Ti): torta (fatia com recheio e
  cereja), tigela de jabuticabas, bolo de cenoura com cobertura,
  melancia, sanduíche e coxinha em rodízio sem repetir seguido
  (1ª entrada da sessão é a torta). Cada toque é uma **bocada** com
  efeito de comer: cabeça abaixa pra comida, boca abre e mastiga
  nhac-nhac, bochecha estufa, migalhinhas voam, a comida ganha
  entalhe de mordida e sai som de nhac (`JQ_SND_NHAC`, dois nhacs
  macios sintetizados, pelo mesmo hook dos fidgets). Na 4ª bocada
  aplica `JQ_EV_FEED`, salva e mostra “NHAC NHAC”; toque seguinte
  volta pra Cuidar. Override `JQ_SIM_FOOD=torta|jabuticaba|bolo|
  melancia|sanduiche|coxinha` (padrão da captura: torta no meio da
  bocada). Screenshots: `sim-comer-<comida>` (+ `-redonda`).
- **Banho** — banheiro de fundo (azulejo, espelho, janela fosca,
  toalha pendurada, chuveiro pingando, pia, piso quadriculado) e
  banheirinha com **escovinha seguindo o dedo** (cabo, cerdas e
  espuminha nela): esfregar pinta montinhos de espuma onde a escova
  passa, que ficam e vão cobrindo o Juquinha/banheira. Bolhas
  nascem da espuma, sobem balançando e **estouram com ploc**
  (anelzinho) no topo ou ao tocar nelas (com som de pop). Completar
  aplica `JQ_EV_BATH`, salva, faz **enxágue** rápido de chuveirinho
  derretendo a espuma e mostra “CHEIROSO” brilhando.
- **Saúde** — frasco de remédio e colher; tocar aplica
  `JQ_EV_MEDICINE` uma vez, cara de “ECA REMEDIO”, cruzinhas de
  melhora subindo, salva.
- **Dormir** — quartinho escuro, caminha com cobertor, Zzz subindo
  e barrinha de energia; entrar apaga a luz (`sleeping`), tocar
  acorda e volta pra Cuidar. Voltar pelo botão/swipe **mantém
  dormindo** (só o toque na cena ou o botão Dormir acorda), e
  dormindo as outras ações seguem bloqueadas.

Lógica pura em `include/jq_care_scenes.h` (recompensa uma vez por
entrada na cena, sem farm tocando repetido), teste em
`tests/test_care_scenes.c`. Overrides:
`JQ_SIM_PAGE=comer|banho|saude|dormir` (momento bonito da animação).
Screenshots reais 466×466: `sim-cuidar-{comer,banho,saude,dormir}`
(+ `-redonda`). Limites: som das cenas sintetizado e entregue no
mesmo hook fraco dos fidgets (saída de verdade só com a placa);
toque contínuo (esfregar) provado só no simulador.

## Balão com a resposta real do Muse (v9, 27/12/2026)

A legenda do SDK (`muse_state_caption`) é repassada ao renderer por
`juquinha_set_caption()` (patch `JUQUINHA_CAPTION` em `muse_ui.c`,
aplicado pelo `install_v3.sh`, que também suprime a faixa de legenda
padrão do SDK pra tela ficar cheia). Lógica pura em
`include/jq_caption.h`: UTF-8 dobrado pra maiúsculas sem acento (a
fonte 3×5 não tem acento), quebra em linhas de 20 colunas e páginas
de 4 linhas que viram a cada 3,5 s; teste em `tests/test_caption.c`.
O balão é desenhado pelo renderer nas telas Escuta/Respondendo — o
balão fixo com texto de mentira saiu da arte (`gen_art_v2.py`) — e,
com balão na tela, relógio, setinha de voltar e faixa de legenda de
baixo saem da frente. Ao terminar de falar, a tela Respondendo segura
o balão por 4 s + 3,5 s por página antes de voltar pra Home.
Overrides: `JQ_SIM_PAGE=respondendo|escuta` com
`JQ_SIM_CAPTION="texto"`, ou scenario do simulador
(`face=speaking` + `caption=...`, caminho real da legenda).
Screenshots reais 466×466: `sim-v9-balao-redonda` e
`sim-v9-balao-escuta-redonda`. Limites: no simulador a legenda é de
teste; a resposta de verdade (transcrição, tempo de chegada da
legenda, leitura na tela redonda) só prova com a placa pareada.

## Fidgets 8-bit coloridos, som e vibração (v10, 27/12/2026)

Visual novo dos fidgets: o traço branco vira bloco 2×2 tingido na cor
de cada fidget sobre o preto (`fg_styled`), menu colorido item a item
e direto — o atalho de fidgets abre o menu de ícones, e o último
item do menu é VOLTAR (11 fidgets com física/gestos/sons intactos:
zíper puxa, bolinha pega e arremessa com inércia, bolhas estouram).
Voltar: swipe da borda esquerda ou toque na aba clarinha da borda.
Cortes corrigidos: zíper deslocado pra cima (toque acompanha),
Newton com ângulo limitado pra bola não sair do círculo, parede
externa do labirinto desenhada. Apertar mostra o sprite do Juquinha
grandão, bochecha amassando pra dentro e expressão pelo humor
(neutro/feliz/sarcástico/puto). Som: na placa, o hook fraco toca no
alto-falante via `muse_voice_play_sound` (sons de app do SDK; ele
recusa sozinho enquanto o Muse ouve/fala) — exige
`CAPABILITIES_REGISTRY`, que o `install_v3.sh` liga no Kconfig
(patch `JUQUINHA_SOUND`). Vibração: `include/jq_haptic.h` mapeia
evento → ms (tec 30, pop/apertar/quique/nota 45, tonto/puto 100,
vitória 180), motor no GPIO16 via transistor (ver
`docs/ligacao-sensor-vibracall.md` — nunca direto no GPIO), com
trava anti-metralhadora entre pulsos. Teste em `tests/test_haptic.c`
(10 suítes verdes). Screenshots reais 466×466:
`sim-v10-{menu,bolinha,ziper,bolhas,apertar,newton}-redonda`.
Limites: alto-falante, motor e GPIO só provam na placa de verdade;
no simulador, `JQ_SIM_HAPTIC=1` registra "vibra N ms" no stderr.
A carinha branca de espera, que tinha saído do menu na v10, foi
removida de vez do código na noite de 27/12/2026 a pedido do Ti
("Feio demais pode tirar").

## Atividade, popup de dado e sono de bateria (28/12/2026)

Três ideias do Pana Jarvis adaptadas, mockups aprovados pelo Ti antes
do código. Lógica pura em `include/jq_status.h`, teste em
`tests/test_status.c` (11 suítes verdes).

- **Cartel de atividade**: nas telas Escuta/Respondendo, pílula escura
  com borda/pontinho na cor do estado e texto "PENSANDO - 14S" (passou
  de um minuto, "1M15S"). O estado e o cronômetro vêm do SDK
  (`muse_pose_t.mode`/`mode_t`, que zera ao trocar de estado):
  OUVINDO azul, PENSANDO roxo, FALANDO verde, ERRO vermelho. Limite
  honesto: o SDK não expõe nome de ferramenta, então nada de
  "buscando/lendo" inventado. Override: `JQ_SIM_ACTIVITY=pensando:14`.
- **Popup de dado grande**: quando a legenda da resposta contém preço
  em R$, horário HH:MM válido, percentual ou número com unidade
  conhecida (e-mails, mensagens, graus, km, min, horas, dias), um
  cartão com faixa âmbar de rótulo, o dado gigante e linha de apoio
  aparece por 6 s sobre a tela, sem esconder a cara; toque dispensa.
  Regra conservadora: número solto ("3 cachorros", ano) não vira
  popup. Override: `JQ_SIM_POPUP="MONITOR S5|R$ 1.250|bateu no seu teto!"`.
- **Sono de bateria**: 30 s sem interação fora de conversa, fidget,
  jogo e cena de cuidado → tela de sono econômico (preto puro AMOLED,
  relógio grande âmbar, face dormindo, bateria e "TOQUE PRA
  ACORDAR"), com o mesmo deslocamento anti burn-in do AOD. Toque,
  botão (mode) ou movimento (`juquinha_ui_motion()`, gancho pro IMU
  da placa) acordam pra Home. Na bateria, aos 150 s sem interação o
  firmware pede o corte de energia (`muse_input_request_power_off`) —
  isso só acontece na placa de verdade; no simulador a tela de sono
  é o que se prova. O percentual vem de `muse_state_power()` quando a
  placa expõe; sem dado, o ícone some em vez de inventar número.
  Overrides: `JQ_SIM_PAGE=sono`, `JQ_SIM_BATTERY=82`. O AOD manual
  pela luinha continua existindo; o sono é o automático, e o timeout
  de 2 min dos fidgets pro AOD segue como estava.

Screenshots reais 466×466: `sim-atividade-redonda`,
`sim-popup-dado-redonda` e `sim-sono-bateria-redonda` (comparáveis
aos mockups `mockup-*-redonda`).

### Cara por estado do agente (28/12/2026)

Pedido do Ti depois de saber que o SDK não expõe busca/lê/escreve:
a cara muda só pelos quatro estados reais, com transição suave
(`jq_face_step`, ~0,3 s) e lógica pura em
`jq_face_for_activity()` (`include/jq_face.h`, que ganhou olhar
direcionado `gaze_x/gaze_y` no brilho do olho; teste em
`tests/test_status.c`).

- **OUVINDO**: corpo de orelha em pé, olho arregalado atento, boca
  fechada.
- **PENSANDO**: olho semicerrado olhando pra cima/lado,
  sobrancelha de concentração, boquinha pequena e pontinhos roxos
  animados do lado da cabeça.
- **FALANDO**: olho vivo e boca abrindo/fechando no lip-sync (no
  simulador sem nível de voz, envelope simples pra não congelar).
- **ERRO**: orelha caída, sobrancelha pra dentro, boca virada,
  sem blush e selinho vermelho "!" — puto/confuso sem ficar feio.

Fora da conversa o humor do bichinho continua mandando (Home,
Cuidar, Apertar intactos). Screenshots reais 466×466 com cartel:
`sim-cara-{ouvindo,pensando,falando,erro}-redonda`, gerados com
`JQ_SIM_ACTIVITY=<estado>:<segundos>` + cenário `face=` do
simulador. Limite: na placa, a troca de cara acompanha o `mode`
real do SDK; conversa de verdade só prova com a placa pareada.

### Toque pra calar (28/12/2026, parceiro Claude)

Tocar na tela de resposta falando/pensando interrompe, fecha o
balão/popup e volta pra Home; com a resposta já acabada (leitura do
balão) ou em erro, o toque só fecha, sem mandar nada. Dica visual
"TOQUE PRA CALAR" em pílula abaixo do balão só nos primeiros 4 s
de cada turno falando/pensando (pensando e falando contam juntos,
fade de 0,5 s no fim; turno novo mostra de novo) — o gesto continua
valendo depois que ela some. Lógica pura
`jq_hush_decide()`/`jq_hush_next()`/`jq_hush_hint_alpha()` em
`include/jq_status.h` (teste em `tests/test_status.c`); o renderer
amarra no toque pra baixo (`juquinha_ui_touch` fase 0) e no clique
(`juquinha_ui_tap`), sem carinho acidental nem disparo duplo.

Na placa, o `install_v3.sh` injeta `juquinha_hush()` no
`muse_ui.c` do SDK (patch `JUQUINHA_HUSH`, idempotente): um
aperta-e-solta do botão de falar (`muse_input_press` +
`muse_input_touch_talk(true/false)`). O SDK descarta toque menor
que 250 ms (`HOLD_MS` em `muse_voice.c`) como fala, então não abre
gravação vazia. Depois de calar, legenda atrasada é ignorada e o
balão não reabre; a trava solta no próximo turno (ouvindo).
Descanso da v11 do parceiro não entrou de novo: já existia aqui
(sono de bateria, melhor que o AOD dele). Screenshots reais 466×466:
`sim-toque-pra-calar-redonda`, `sim-dica-calar-visivel-redonda`
(falando a 1 s, dica presente) e `sim-dica-calar-sumiu-redonda`
(mesma fala a 8 s, sem dica). Roteiro de teste na placa:
`../docs/roteiro-de-teste.md`. Limite: interrupção real, tempo de
reação e ausência de gravação vazia só provam na placa pareada
(itens 5 e 6 do roteiro).

### Ícone de bateria na Home e no AOD (28/12/2026, v11 do parceiro)

Avaliação da v11 completa (9 patches; 1–8 já integrados): o patch 9
trazia descanso após 30 s (nosso sono de bateria já cobre, com
relógio grande, percentual e corte aos 150 s — descartado), toque
no balão pra interromper (nosso toque pra calar já cobre e é mais
forte: toque pra baixo, trava de legenda, dica com prazo —
descartado) e bateria na tela. Deste último entrou o que faltava:
pilha 8-bit 22×10 sob o relógio da Home e esmaecida (45%) no AOD
manual acima do nome, adaptada ao `s_battery_pct`/`s_charging` que
já lemos de `muse_state_power()` — sem o hook `juquinha_set_power`
nem o `sleep_s=150` do patch original (nosso corte já é 150 s).
Cor: verde normal, vermelho ≤20%, azul carregando; sem leitura
(-1), não desenha. A tela de sono unificou a mesma semântica
(antes vermelho só ≤15% e sem azul). Lógica pura
`jq_battery_state()`/`jq_battery_fill_px()` em `include/jq_status.h`
+ asserts em `tests/test_status.c`. Screenshots reais 466×466:
`sim-home-bateria-redonda` (82%, verde), `sim-home-bateria-baixa-redonda`
(15%, vermelho) e `sim-aod-bateria-redonda`. Limite: percentual e
carregamento reais só provam na placa; no simulador,
`JQ_SIM_BATTERY=<pct>`.

### Céu vivo contínuo (28/12/2026, parceiro Claude)

Pacote `ceu-vivo.mbox` integrado (um hunk manual por causa do ícone
de bateria que entrou depois da base dele). Comparado com uma versão
simples feita aqui (só mistura de paleta por hora), a do parceiro
ganhou: sol e lua andam em arco com a hora, alvorada/entardecer com
alaranjado, nuvens passeando e chuva com começo/fim graduais.

- `include/jq_sky.h`: `jq_sky_night()` (0 dia, 1 noite; 5h30–6h30
  clareia, 17h30–19h escurece, smoothstep, sem salto por minuto),
  `jq_sky_warm()` (alaranjado ~6h/18h), `jq_sky_body()` (arco do
  sol 6h–18h e da lua 18h–6h) e `jq_sky_step_wet()` (chuva arma/
  limpa em ~30 s; nuvens primeiro na chegada, chuva para primeiro
  na saída). Teste em `tests/test_sky.c` — 12 suítes verdes.
- Arte regenerada (`assets/gen_art_v3.py`): mesma geometria nas três
  variantes (mistura não duplica folha), sol/lua/nuvens fora da arte
  (são do renderer) e `jq_sky_mask` (1 bit/pixel) pra o astro
  passar atrás da serra. `install_v3.sh` copia `jq_sky.h`.
- Renderer: `bg_px()` mistura dia→chuva→noite + calor do
  amanhecer/entardecer, desenha astro com halo, nuvens de tempo bom
  e nuvens de chuva entrando/saindo pelos lados; gotas e vaga-lumes
  em quantidade gradual. `JQ_SIM_ENV=dia|noite|chuva` continua
  forçando cenário; sem forçar, a hora manda e a chuva vem do clima.
- Screenshots reais 466×466: `sim-ceu-05h-redonda` (madrugada),
  `sim-ceu-06h-redonda` (alvorada), `sim-ceu-12h-redonda` (sol
  alto), `sim-ceu-18h-redonda` (entardecer) e
  `sim-ceu-20h-redonda` (noite), com `JQ_SIM_TIME` e clima
  desligado (`JQ_SIM_WEATHER_FILE=/dev/null`). GIFs do parceiro:
  `dia_passando.gif` e `chuva_chegando_e_saindo.gif` no pacote.
  Limite: passagem real da chuva e hora do relógio da placa só
  provam com a placa pareada.

### Tela de carregamento (28/12/2026, desenho do Ti)

Mockups aprovados (`mockup-carregamento-barra-{15,40,70,100}-redonda`):
preto puro AMOLED, aro grosso preenchido em volta da tela com
pontas arredondadas (0% e ponta que avança; 100% fecha a volta
junto do percentual), cor viajando ao longo da barra
(vermelho → laranja → amarelo → verde, interpolada entre âncoras
em `jq_charge_color()`), percentual pequeno embutido na linha do
aro no topo interrompendo a barra, sem texto "CARREGANDO" e sem
relógio. Juquinha grandão no centro com raiozinho pulsando.

Refinamento do Ti: o Juca fica mais ativo conforme carrega —
`jq_face_for_charge()` interpola marcos (0/15 sonolento de olhos
fechados, 40 acordando, 70 acordado, 90 animado, 100 olho
esbugalhado com `open` 1,45 e boca aberta); o corpo acompanha
(orelha caída <40%, neutra <85%, em pé depois). Movimento leve
contínuo pra não marcar o AMOLED: respiração/balanço com ritmo e
amplitude crescendo com a carga + deslocamento anti burn-in do
AOD (`jq_aod_offset`) na cara, no raio, no percentual e no centro
do aro.

Comportamento (`jq_charge_decide()` em `include/jq_status.h`):
plugou/carregando (ou `charge_done`) entra a partir de tela calma
(Home/Agenda/Luzes/Clima/Cuidar/Menu/Sono/AOD), sem interromper
conversa, fidget, jogo ou cena de cuidado — nesses casos espera
voltar pra uma tela calma. Toque volta pra Home e dispensa até
desplugar/replugar. Desplugou (sem USB e sem charging) sai pra
Home. A 100% o carregador pode parar de reportar `charging` com o
cabo plugado: o USB segura a tela até toque/desplugar. Sem leitura
de percentual (-1): trilho apagado e cara sonolenta, sem número
inventado. Na tela de carregamento o sono econômico não entra
(ela é a tela de repouso no cabo).

Overrides: `JQ_SIM_PAGE=carregando JQ_SIM_BATTERY=<pct>` (carregando
forçado) e `JQ_SIM_CHARGING=1` em qualquer tela. Asserts novos em
`tests/test_status.c` (cor/âncoras/clamp, matriz de
entrada/saída, progressão da cara) — 12 suítes verdes,
`install_v3.sh` e build do simulador OK. Screenshots reais
466×466: `sim-carregando-15-redonda` (sonolento),
`sim-carregando-70-redonda` (acordado) e
`sim-carregando-100-redonda` (esbugalhado). A entrada pelo
cenário do simulador (`battery=70 usb=true charging=true`, sem
override de página) também caiu na tela. Limite honesto: o toque
de cenário do simulador não chega ao renderer (nem na tela de
sono), então dispensar pelo toque, detecção real do cabo e
percentual de verdade só provam na placa pareada.

### Tela Clima por condição (28/12/2026, pedido do Ti)

A tela Clima deixou de ser arte fixa: varia com a condição real do
Open-Meteo (`s_wx.cond/raining/is_day`, que já existiam). Seleção
pura `jq_clima_scene()` em `include/jq_sky.h` (+ asserts em
`tests/test_sky.c`): chuva/tempestade manda mesmo à noite; depois
noite (`is_day=0`, ou relógio via `jq_sky_night` se `is_day`
faltar); nublado/nevoa de dia; resto (limpo/desconhecido de dia) é
sol. Sem dado válido devolve -1 e a tela mantém o comportamento
atual: arte base + "SEM REDE / TENTANDO" na plaquinha.

Variantes (renderer tinge a arte base e desenha o céu por cima;
plaquinha de dados e título não tingem nem recebem céu, pra
legibilidade em todas):

- **Sol**: tingimento quente leve, solzão com raios e nuvenzinhas
  brancas, Juca de óculos de sol (lentes com brilho diagonal).
- **Nublado**: cena cinzenta azulada, nuvenzonas claras cobrindo o
  sol da arte.
- **Chuva**: cena escura azulada, nuvens carregadas, gotas animadas
  (mesmo motor da Home, sem cair sobre a plaquinha nem debaixo do
  guarda-chuva) e guarda-chuva aberto vermelho/amarelo sobre o Juca.
- **Noite**: cena azul-marinho, lua crescente no lugar do sol e
  estrelas piscando no céu.

Override determinístico pra screenshot:
`JQ_SIM_PAGE=clima JQ_SIM_CLIMA=sol|nublado|chuva|noite` força a
variante com dado de exemplo (temp/condição/umidade/vento) e não
busca rede. Screenshots reais 466×466 com máscara redonda:
`sim-clima-sol-redonda`, `sim-clima-nublado-redonda`,
`sim-clima-chuva-redonda` e `sim-clima-noite-redonda`. 12 suítes
verdes, `install_v3.sh` e build do simulador OK. Limite: dado real
do Open-Meteo só prova na placa pareada (no simulador é exemplo ou
`JQ_SIM_WEATHER_FILE`).

### Navegação Home/Menu (28/12/2026, desenho do Ti)

Home limpa sobre a arte original do pomar céu vivo intacta
(`jq_bg_home_*` + céu vivo, sem fundo refeito): saíram os 4
atalhos de baixo e o coraçãozinho lateral; entraram **duas
bolinhas pequenas embaixo**, mesmo estilo vaga-lume dos ícones —
coração 8-bit rosa pequeno (Cuidar) e Menu (três barrinhas
douradas) ao lado, sem escrito embaixo, brilho pulsante; área
tocável continua generosa.
Botão CUIDAR grande rosa foi desenhado, rejeitado pelo Ti
("ficou feio esse tbm") e trocado pelas bolinhas.

Tela Menu nova (`PAGE_NAVEGACAO`): fundo igual ao de fora (mesmo
`bg_px` da Home — céu vivo, ambiente, chuva e vaga-lumes) e os
mesmos ícones vaga-lume Agenda/Luzes/Clima/Fidgets, maiores, em
grade 2×2, título MENU e Voltar em pílula escura. Comportamento:
Cuidar → Cuidar; Menu → Menu; item → Agenda/Luzes/Clima/menu de
fidgets; Voltar/swipe → Home. Voltar de subpágina (seta, swipe
da borda ou VOLTAR do menu de fidgets) retorna ao Menu quando
veio dele (`s_from_menu`), senão pra Home. Carinho tocando o
Juquinha, luinha AOD, conversa interrompendo, toque pra calar,
cartel/popup/caras, bateria, sono e carregamento (os dois também
a partir do Menu, tela calma/elegível) intactos.

Lógica pura em `include/jq_status.h` (`jq_nav_home_hit`,
`jq_nav_menu_hit`, `jq_nav_back` + geometria `JQ_NAV_*`
compartilhada entre desenho e toque; áreas tocáveis generosas
mesmo com bolinha pequena) com asserts em `tests/test_status.c`.
Overrides: `JQ_SIM_PAGE=home|menu` (menu = navegação nova;
`fidgets` continua o menu de ícones dos fidgets). Screenshots
reais 466×466 com máscara redonda, conferidos contra os mockups
e contra a Home original (cenário idêntico): `sim-home-nav-redonda`
(duas bolinhas) e `sim-menu-nav-redonda`. 12 suítes verdes,
`install_v3.sh` e build do simulador OK. Entra no mesmo pacote
da tela Clima por condição, ainda sem commit.

### Temperatura no cenário Home/Menu (29/12/2026, pedido do Ti)

Antes a temperatura não mudava nada fora da plaquinha da tela
Clima (provado: Menu às 12h com 8 °C e 38 °C saía pixel a pixel
idêntico). Agora Home e Menu — mesmo `bg_px` — mudam gradual com
`s_wx.temp_c` do Open-Meteo:

- **Frio**: fator `jq_temp_cold()` cheio a ≤8 °C, some aos 18 °C
  (smoothstep). Cenário tinge azulado (até ~23% de mistura já
  combinada com hora/chuva), Juca da Home solta fumacinha de
  respiração dos lados do focinho e treme 1 px de leve. Sem neve
  inventada em Contagem.
- **Agradável (18–28 °C)**: nenhum efeito, cenário normal.
- **Calor**: fator `jq_temp_heat()` nasce depois dos 28 °C e fica
  cheio aos ≥35 °C. Cenário tinge dourado, halo do sol cresce e
  fortalece, Juca suando (2–3 gotinhas caindo) e de língua pra
  fora balançando acima de ~31 °C.
- **Combinação** (`jq_temp_effect()`, pura em `include/jq_sky.h`):
  chuva atenua frio e calor, noite atenua o calor (×0,25) e
  reforça o frio (×1,0 contra ×0,78 de dia). Sem dado válido os
  fatores são zero — comportamento anterior intacto. Ícones do
  Menu, bolinhas, relógio e plaquinha não tingem (overlay depois
  do fundo), legibilidade preservada. Tela Clima não regrediu.

Override determinístico: `JQ_SIM_TEMP=<°C>` força a temperatura
(sem rede, com `JQ_SIM_WEATHER_FILE=/dev/null`). Asserts novos em
`tests/test_sky.c` (âncoras, faixa agradável, sem salto por grau,
frio/calor nunca juntos, atenuações e sem-dado) — 12 suítes
verdes, `install_v3.sh` e build do simulador OK. Screenshots reais
466×466 com máscara redonda, mesmo horário (12h) pra comparar:
`sim-temp-8-redonda` (azulado + fumacinha), `sim-temp-24-redonda`
(normal) e `sim-temp-38-redonda` (dourado + suor + língua), mais
`sim-temp-menu-38-redonda` provando o Menu tingido com ícones
legíveis. Sem commit, junto do pacote navegação + clima variando.
Limite: temperatura real do Open-Meteo só prova na placa pareada.


### Menus suaves do Claude (29/12/2026, pedido do Ti)

Pacote do parceiro integrado como os menus oficiais: botões e
ícones suaves em alta resolução por distância com sinal
(`include/jq_ui.h`, lógica pura de entrada `ui_pop_in` e toque
`ui_press`, asserts em `tests/test_ui.c` — 13 suítes verdes).
Home mantém o pomar original e troca as bolinhas por botões
coloridos coração rosa/menu dourado/luinha azul. Menu ganha céu
próprio por hora (gradiente interpolado com dither na escala
RGB565, astro, estrelas, nuvens, serras e chuva) e botões
redondos Agenda/Luzes/Clima/Fidgets. Cuidar mostra botões em
volta do Juca com anel de status da necessidade e posição do
Juca corrigida. Fidgets ganham discos coloridos, uma cor por
brinquedo, ícones antigos encolhidos dentro. Voltar de
subpágina vira botão suave roxo com seta; o Voltar do Menu
também é essa bolinha (centro embaixo, só a setinha pra
esquerda, sem escrito — pedido do Ti em 29/12/2026, no lugar
da pílula "← VOLTAR"), com toque generoso ao redor.

Ajustes na integração: temperatura do cenário preservada no céu
novo do Menu (frio azulado/calor dourado/halo/serras; provado
8 °C × 38 °C com 175.851 pixels diferentes), nublado real fecha
o céu do Menu, popup de dado desenha por cima dos botões,
amostra por célula do SDK aplica a camada suave e a coordenada
do pixel real (`hx,hy`) passou a ser parâmetro explícito — o
pacote guardava em globais e o LVGL desenha faixas em paralelo
(2 draw units), o que corrompia linhas e rótulos do Menu.
Sem forçar redesenho cheio: no simulador o Menu invalida cerca
de 2,72 milhões de pixels em 2 s a 25 Hz.

Screenshots reais 466×466 com máscara redonda, conferidos contra
a grade do parceiro: `sim-menus-suaves-home-redonda`,
`sim-menus-suaves-menu-dia-redonda`,
`sim-menus-suaves-menu-noite-redonda`,
`sim-menus-suaves-cuidar-redonda` e
`sim-menus-suaves-fidgets-redonda`. `install_v3.sh` copia
`jq_ui.h`; build do simulador OK. Limites: FPS real no ESP32-S3,
toque e céu/temperatura reais só provam na placa pareada;
animação de apertar quase não aparece no fluxo normal porque a
navegação acontece já no toque pra baixo (entrada e flutuação
funcionam).

## Menu 5 bolinhas + Configs (29/12/2026, desenho aprovado pelo Ti)

Sem commit nesta etapa — screenshots pro Ti julgar. Menu com 5
bolinhas do mesmo tamanho alinhadas 3+2 (Agenda, Luzes, Clima,
Fidgets, Configs engrenagem cinza suave), ícones sem mudar,
voltar bolinha separada embaixo. Configs é lista rolável
(arrastar rola sem disparar controle; slider acompanha o dedo;
toque curto aplica no soltar; swipe da borda e bolinha voltar
retornam ao Menu) de cartões escuros sobre o céu dos menus
suaves, com glifos minúsculos novos na fonte pixel.

Itens chamando o SDK de verdade (`cfg_apply`/`cfg_refresh` no
renderer, estado relido a cada frame): tempo de tela stepper
oficial (nunca/10 s/30 s/1/2/5 min), dormir quando carregado,
brilho slider 10–100, volume slider 0–100, alto-falante toggle,
Wi-Fi status+toggle (linha abre lista de redes do
`muse_wifi_scan`; aberta conecta via `muse_settings_set_wifi`,
com senha avisa "Senha pelo celular" — sem teclado nesta
entrega), vibração toggle (gateia também o motor GPIO16 dos
fidgets), sons dos fidgets toggle próprio salvo (NVS
`juquinha/fidget_snd` na placa; arquivo `<JQ_SIM_SAVE>.configs`
ou `JQ_SIM_CONFIGS` no simulador), Bluetooth status+toggle (`muse_ble_phone_setup`), Bateria e
Sobre só status (versão de `esp_app_get_description`).

Sono reconciliado: o tempo de tela do usuário manda — nunca não
dorme sozinho nem desliga; timeout entra no sono econômico;
carregado no cabo com "dormir quando carregado" desligado segura
a tela; corte de energia na bateria = max(150 s, timeout +
120 s) de inatividade, só já dormindo e só na placa; fidget cai
pro AOD pelo mesmo tempo (nunca = não cai). Conversa/popup/
arrastar continuam segurando acordado. Lógica pura em
`include/jq_configs.h` (geometria/scroll/slider/stepper/hit/
sono) + `tests/test_configs.c`; ícones novos em `jq_ui.h`
(engrenagem, relógio, alto-falante, Wi-Fi, vibração, nota,
Bluetooth, bateria, info). 14 suítes verdes
(`gcc -std=c11 -Wall -Wextra -Werror`), `install_v3.sh`
idempotente (copia `jq_configs.h`), build do simulador OK.

Screenshots reais 466×466 com máscara redonda conferidos contra
os mockups aprovados: `sim-menu-5-bolinhas-redonda.png`,
`sim-configs-topo-redonda.png`, `sim-configs-rolada-redonda.png`
e `sim-configs-wifi-redonda.png` (`JQ_SIM_PAGE=menu|configs|wifi`,
`JQ_SIM_CONFIGS_SCROLL=278` no fim da lista; padrões do stub do
simulador: tempo 2 min, brilho 75, volume 60,
Wi-Fi desligado). Toque de cenário do simulador não chega ao
canvas (nem na Agenda, pré-existente): toque contínuo, Wi-Fi
real, brilho/volume/vibração e scan só provam na placa.

## Toque leve no BOOT apaga/acorda (29/12/2026, pedido do Ti)

Sem commit nesta etapa. Igual celular, sem quebrar o
push-to-talk: apertar e soltar o BOOT (tecla de falar da 1.75
Standard) em menos de 250 ms — limiar `HOLD_MS` do SDK, que já
descarta o toque curto como gravação — entra na tela de sono
econômico em tela calma (Home/Menu/Configs e subpáginas
Agenda/Luzes/Clima/Cuidar/Wi-Fi) e acorda pra Home dormindo
(sono/AOD do renderer ou painel apagado pelo SDK). Segurar
≥250 ms continua fala; soltar envia. Conversa
(ouvindo/pensando/falando), fidget, jogo, cena de cuidado e
tela de carregamento não apagam no toque acidental;
pareamento, menu do SDK, senha, app e vídeo tomam o botão e
também não alternam.

Como liga: o modo "ouvindo" do SDK só entra depois dos 250 ms,
então o renderer sozinho não enxerga o toque curto. O
`install_v3.sh` aplica o patch `JUQUINHA_BOOT_TAP` em
`muse_input.c`, chamando `juquinha_boot_edges()` só nas bordas
da tecla física (`own`, depois do prompt de update; bench e
toque na tela não passam), com painel apagado e bloqueio
(pareamento/menu/senha/app/vídeo) do instante do aperto. O
renderer guarda snapshot de página/modo no aperto e aplica a
ação pendente no frame seguinte, com trava se a página mudou.
Lógica pura `jq_boot_decide()`/`jq_boot_page_calm()` em
`include/jq_status.h` (páginas espelhadas com asserts de
compilação no renderer), asserts em `tests/test_status.c`.
14 suítes verdes (`gcc -std=c11 -Wall -Wextra -Werror`),
`install_v3.sh` idempotente, build do simulador OK sem warning
novo. Sem mudança visual: reaproveita
`sim-sono-bateria-redonda.png`. Limite honesto: tecla física,
painel apagado/acordado e tempos reais só provam na placa
pareada; no simulador vale a lógica pura + build.

## Ajustes das Configs do Claude (29/12/2026, sem commit)

Update do parceiro integrado sobre o estado local (incluindo o
toque leve no BOOT, também sem commit; o bloco novo do
`install_v3.sh` entrou depois do `JUQUINHA_BOOT_TAP`):

- **Rolar não muda a barra**: nada muda de valor no primeiro
  toque. O gesto (`jq_cfg_gesture()` em `jq_configs.h`) só vira
  deslize com movimento horizontal claro começando na metade da
  barra; vertical rola a lista; toque parado solto vale como
  toque, inclusive na barra.
- **Texto legível**: rótulos das Configs em maiúsculas (a fonte
  3×5 só é legível em caixa alta), alinhados sem corte, glifo do
  M corrigido; Bateria/Sobre com status embaixo do nome.
- **Nomes claros**: "Vibração geral" e "Parear celular" no lugar
  de "Vibração" e "Bluetooth".
- **Toque duplo pra derrubar a rede**: desligar o Wi-Fi e
  conectar numa rede aberta pedem segundo toque em 3 s
  (`jq_cfg_confirm()`), com aviso "toque de novo"; ligar o Wi-Fi
  continua um toque só. Rede com senha segue "Senha pelo
  celular".
- **Redesenho total nas telas de texto fino**: Configs, Wi-Fi,
  Navegação, Menu, Cuidar e Home repintam inteiras
  (`juquinha_full_redraw()` + patch `JUQUINHA_REDRAW` do
  `install_v3.sh` em `muse_ui.c`), sem resto do quadro anterior
  da amostragem por célula do SDK.

Asserts novos em `tests/test_configs.c` (gesto + confirmação);
14 suítes verdes, `install_v3.sh` idempotente. Screenshots
`sim-configs-ajustes-{topo,rolada,wifi}-redonda.png`. Limites:
gesto e toque duplo com dedo de verdade, e o custo do redesenho
total em FPS/bateria, só provam na placa pareada.

## Performance (29/12/2026, otimizações 1–3, sem commit)

Análise mediu frame completo caro no desktop (Home/Menu/Configs) e
estimou 6–18 fps na placa nas telas de redesenho total. Implementado
no simulador, visual idêntico pixel a pixel (comparação de frame
fixo antes/depois em 9 telas):

1. **Grade lógica 233×233**: nas telas lógicas, `muse_pixel_scale`
   calcula cada célula uma vez por linha (cache local da faixa, sem
   compartilhar entre as 2 draw units) e amplia 2×; botões suaves
   seguem em 466 dentro da caixa deles. Menu/Configs/Wi-Fi/fidgets
   seguem por pixel.
2. **Redesenho sob demanda**: `juquinha_redraw_mode()` (lógica pura
   `jq_redraw_decide()` em `jq_status.h`) — Configs/Wi-Fi parados
   pulam o frame (assinatura de rolagem/valores/Wi-Fi/segundo);
   Home/Menu/Cuidar repintam inteiros no teto de 12,5 fps; troca de
   tela sempre repinta. Patch `JUQUINHA_REDRAW` do `install_v3.sh`
   migrou pro modo 0/1/2 (pula/parcial/inteira), idempotente.
3. **Hoist por frame**: `frame_prep()` no fim do render calcula
   respiração, céu/temperatura, nuvens, serras (LUT por coluna),
   gradiente dos menus (LUT linha×dither, refeita só quando
   hora/clima muda), flutuação/pop dos botões e vida do pomar uma
   vez; o desenho só lê. Nada é escrito durante o desenho das
   faixas em paralelo.

Benchmark desktop (frame completo 466×466, melhor de 30–50):
Home 52,3→4,9 ms, Home chuva 71,5→13,0 ms, Menu 55,1→22,1 ms,
Configs 47,4→19,4 ms, Cuidar 21,7→9,1 ms. Configs parado:
217 mil px/frame → 0 (só assinatura). 14 suítes verdes, install
idempotente, build do simulador OK. Screenshots
`sim-perf-{home-dia,menu,configs}.png`. FPS/bateria reais, toque e
custo da arte em PSRAM só provam na placa pareada.

## Fidgets brancos sobre AMOLED (30/12/2026, Claude parceiro, sem commit)

Direção do Ti (29/12/2026): branco em alta definição sobre preto
AMOLED puro, simples, que a placa suporte, física/gestos/sons/
vibração intactos. Novo `include/jq_fgdraw.h`: a cada frame monta
lista de formas (disco/anel/segmento/caixa, até 900) a partir do
estado de `fidget.h` e amostra em 466 com cobertura suave; caixa
envolvente por forma + cache de linha **de quem chama**
(`jq_fgd_row_t`, um por faixa — as 2 draw units do LVGL não
compartilham nada; correção na integração sobre o patch original).
Renderer monta a lista no fim do render, desenha branco puro no
`muse_pixel_scale` (fora da grade lógica, resolução real) e o
fidget entrou no redesenho animado (inteiro no teto de 12,5 fps;
a amostragem parcial de célula perde linha fina branca). Menu de
ícones segue nos discos coloridos; desenho colorido antigo
(`fg_styled`) ficou como referência sem uso.

Novidades de movimento/som do parceiro: Apertar vira cabeça de
gelatina (28 molas radiais, orelhas com mola, cara foge do dedo;
expressões neutro/feliz/sarcástico — olhos `> <` —/puto em traço)
com boing (`JQ_FG_BOUNCE`) ao soltar; spinner ganha rastro e tec
a cada terço de volta (`JQ_FG_TEC`); puxador do zíper balança
como pêndulo; bolinha/Newton com sombra e reflexo; dino
articulado andando sobre o planeta com estrelas. Eventos novos
saem por `pending_events` e são drenados no render seguinte
(som/vibração pelos caminhos existentes, toggles respeitados).

Benchmark desktop (build + amostragem 466×466, melhor de 30):
bolha 10,5 ms (274 formas), bolhas 8,2 (329), spinner 7,4 (156),
labirinto 7,2 (210), violão 7,0 (174), catraca 5,6 (77), Newton
4,4 (37), apertar 3,9 (51), dino 3,1 (90), zíper 2,6 (92),
bolinha 2,5 (18). 15 suítes verdes (`tests/test_fgdraw.c` nova,
compila com `src/fidget.c`), install idempotente, build do
simulador OK. Screenshots
`sim-fidgets-brancos-{menu,ziper,bolinha,apertar,spinner,dino,newton}-redonda.png`.
Limites: toque com dedo, FPS/bateria e o teto de 12,5 fps nos
fidgets só provam/julgam na placa pareada.

## Fidgets com movimento — QMI8658 (30/12/2026, Claude parceiro)

Patch 2/2 do `fidgets-com-movimento.mbox` (1/2 era os brancos,
já no head). Novo `include/jq_imu.h` (lógica pura testável:
amostra em mg → gravidade na tela, sinais/swap de montagem
ajustáveis, suavização 0,35, zona morta 0,02 g, chacoalhada =
tranco > 0,9 g, `moveu` > 0,08 g) + `tests/test_imu.c`.
Renderer lê o QMI8658 direto no I2C da placa (0x6B) só nas
páginas Bolinha/Labirinto — o SDK só liga o sensor na 1.75C
(`qmi8658_motion.c`, gestos de levantar/virar); na Standard
quem lê somos nós. Correções na integração: init alinhado ao
driver provado do SDK (WHO_AM_I=5 conferido, CTRL2 0x0d =
±2 g low-power 21 Hz; o patch trazia 0x06, ODR mais alto sem
necessidade) e sensor desligado ao sair das duas telas
(CTRL7=0; religa ao voltar) — o patch deixava ligado pra
sempre. Sem sensor/erro: desiste após 20 falhas e o dedo
continua valendo (arrastar inclina a mesa, pegar arremessa).
Gravidade: bolinha gx/gy × 520, labirinto × 460 (clamps da
física seguram); chacoalhada só na bolinha, impulso × 260.
Inclinar renova `last_touch_ms` (não cai no sono usando).
`imu_tick()` roda no render, fora das draw units — sem race.
Simulador: `JQ_SIM_IMU="x,y,z"` em mg (constante; chacoalhada
não dá pra simular assim). 16 suítes verdes, install
idempotente, build do simulador OK. Screenshots
`sim-fidgets-movimento-{bolinha-direita,bolinha-esquerda,labirinto}-redonda.png`
(bolinha rolou pro canto inclinado nos dois sentidos).
Limites: orientação real dos eixos, calibragem, consumo do
sensor e sensação da chacoalhada só na placa pareada;
roteiro de conferência em `../docs/roteiro-de-teste.md`.

## Vazamentos de energia (30/12/2026, auditoria pedida pelo Ti)

Correções dos achados 1, 2 e menores, sem commit. (1) IMU no
escuro: patch novo `JUQUINHA_SLEEP_HOOK` no `install_v3.sh`
injeta chamada fraca `juquinha_on_sdk_sleep()` no fim de
`muse_state_set_asleep(true)` (`muse_state.c`); o renderer
desliga o QMI8658 ali, porque com o SDK dormindo o render
para e o `imu_tick()` nunca desligaria com Bolinha/Labirinto
abertos. Inclinar (`moveu`) agora renova também
`s_last_interact` e chama `muse_input_keep_lit("imu")` —
conta pro idle do SDK sem acordar tela apagada.
(2) SONO/AOD de verdade: `sleep_request_tick()` no render
pede `muse_state_set_asleep(true)` quando
`jq_sleep_request()` (pura, `jq_status.h`) diz sim — tela
SONO/AOD, fora de conversa, ainda acordado — independente
do tempo de tela "nunca" (que só veta o automático em
`jq_cfg_sleep_decide`, `jq_configs.h`). Veto do SDK (mic
vivo) pode recusar; o próximo frame pede de novo. Corte de
energia em SONO na bateria: `jq_cfg_sleep_decide` não veta
mais pelo "nunca" e um `esp_timer` (`jq_poweroff`) armado
ao entrar em SONO dispara `muse_input_request_power_off()`
no escuro, conferindo página/sono/bateria ao acordar do
timer (plugou no meio: rearma 60 s). Só na placa; no
simulador o desenho do SONO/AOD continua pra screenshot.
Menores: `imu_off()` só zera `s_imu_ligado` (agora
`volatile`, hook roda noutra task) se o I2C confirmar;
leitura do IMU throttled por `jq_imu_due()` (48 ms ≈
21 Hz); `juquinha_vibrate` arma o timer antes do GPIO e
não liga se armar falhar (+ `esp_timer_is_active` fecha a
corrida); clima com backoff no cache
(`jq_weather_cache_fail`: 60 s dobrando até o TTL de
900 s, sucesso zera; renderer chama em falha do curl —
fetch na placa segue sem implementar, mas já nasce com
backoff). Asserts novos em `test_configs`, `test_status`,
`test_imu` e `test_weather`. 16 suítes verdes, install
idempotente (sleep hook ok → já aplicado). Limites: sono
real, painel apagado, IMU desligando no escuro, corte por
timer e consumo só provam na placa pareada.

## Dormir interativo (31/12/2026, mockup aprovado pelo Ti)

Sem commit nesta etapa (aguardando o "Sobe pro GitHub" do Ti).
Cena própria de verdade, no molde do Comer: entra acordado na
cama com o abajur real de `jq_bg_luzes` aceso; tocar/puxar a
cordinha por código (hitbox r=18 na grade 233) liga/apaga a luz
(cúpula cinza-azul e quarto escurece ao apagar); cobertor
arrastável pra cima cobre e pra baixo descobre (soltar antes da
metade devolve, toque rápido balança pra ensinar). Dormindo =
coberto + escuro: Zzz e balão de sonho por código (osso, bola ou
jabuticaba na paleta do Comer, sorteio sem repetir o anterior),
energia +2 a cada 2 min pelo relógio que já existia. Toque no
Juquinha dormindo: 1º/2º resmungam (HMM../PARA.., bolinhas 1/3 e
2/3, tremidinha) sem acordar e o contador zera devagar sem tocar
(−1 a cada 4 s); o 3º acorda puto (vinheta vermelha, EI! DORMIR!,
luz volta, cobertor bagunçado) pelo evento separado
`JQ_EV_WAKE_ANGRY` — −10 de humor e selo `-10 HUMOR` só com
energia < 50; `JQ_EV_SLEEP` segue alternando (`test_care`
intacto). Energia < 20: bocejo de boca aberta e recusa
Brincar/Estudar na tela Cuidar (`SEM BRINCAR`/`SEM ESTUDAR` +
`DESCANSAR ANTES`). Anti-farm igual ao Comer: sessão
(`jq_dormir_session_t`) preserva luz, cobertor, resmungos e sonho
ao sair pelo voltar e reentrar, sem bônus de entrada. Máximo 3
opções de toque + voltar padrão (voltar mantém dormindo);
`PAGE_DORMIR` entrou no redesenho animado (12,5 fps). O teste
antigo de 1 toque em `test_care_scenes.c` virou a regra dos 3
toques (aprovado com o mockup), com cobertura de resmungo sem
acordar, penalidade só < 50, anti-farm e sonho sem repetir.
16 suítes verdes (`gcc -std=c11 -Wall -Wextra -Werror`),
`install_v3.sh` idempotente, build do simulador OK. Screenshots
reais redondos 466×466 conferidos um a um:
`sim-dormir-{acordado,apagada,dormindo,sonho-osso,sonho-bola,sonho-jabuticaba,resmungo,puto,bocejo}-redonda.png`
(`JQ_SIM_PAGE=dormir`, `JQ_SIM_DORMIR=<estado>`). Limites: gesto
com dedo real a 12,5 fps, som/vibração do resmungo e do acordar
puto e sensação do arrasto só provam na placa pareada; roteiro em
`../docs/roteiro-de-teste.md`.

## Banho interativo (31/12/2026, mockup aprovado pelo Ti)

Sem commit nesta etapa (aguardando o "Sobe pro GitHub" do Ti,
junto com o Dormir). Cena própria de verdade, no molde do
Comer/Dormir: 3 etapas com as ferramentas do próprio banheiro —
escovinha apoiada à direita da banheira esfrega e pinta espuma
em até 3 níveis na grade real (bolhas sobem e estouram),
chuveirinho da parede arrastável com mangueira por código
enxágua derretendo a espuma onde passa, toalha rosa do varal
arrastável seca as gotinhas (varal esvazia); fim com sacudida
(orelhas em pé, arcos e gotinhas em parábola) e selo CHEIROSO.
A ferramenta da etapa atual fica destacada (aro/moldura dourada)
e as outras esmaecidas; ferramenta errada balança pra ensinar a
ordem. Máximo 3 opções de toque + voltar padrão; `PAGE_BANHO`
entrou no redesenho animado (12,5 fps). Limpeza sobe conforme o
gesto pelo evento separado `JQ_EV_SCRUB` (orçamento 100 −
higiene inicial pago 50/30/20% por etapa, sem salto);
`JQ_EV_BATH` (=100) segue intacto (`test_care` sem alteração).
Sujo: manchinhas, linhinhas de cheiro, água turva e patinho de
borracha boiando por código. Já limpo (>90): 1ª tentativa foge
da espuma (SAI ESPUMA!), insistir dá DE NOVO?, patinha barrando
com X, vinheta vermelha e −5 de humor pelo evento separado
`JQ_EV_BATH_REFUSE`, sem mexer na higiene. Sujo demais (<25) só
mostra o estado (SUJO DEMAIS, cara abatida, selo
`-2 SAUDE / 2 MIN`); a regra já existia no núcleo. Água fria no
calor via `jq_temp_heat()` com dado de clima (azul-gelo,
DELICIA!); sem dado, água normal. Anti-farm igual ao Comer:
sessão (`jq_banho_session_t`) guarda etapa, espuma e conclusão
ao sair/reentrar, sem pagar de novo até a higiene cair 20 do
fechamento. Os trechos de `test_care_scenes.c` que esperavam
banho concluído só esfregando e enxágue automático viraram a
sequência de 3 etapas (aprovado com o mockup), com cobertura de
limpeza gradual, etapas na ordem, recusa >90 com −5 só ao
insistir, anti-farm e ferramenta destacada por etapa. 16 suítes
verdes (`gcc -std=c11 -Wall -Wextra -Werror`), `install_v3.sh`
idempotente, build do simulador OK. Screenshots reais redondos
466×466 conferidos um a um:
`sim-banho-{sujo,esfregando,enxaguando,secando,sacudindo,cheiroso,recusa}-redonda.png`
(+ `frio` e `descuidado` de bônus; `JQ_SIM_PAGE=banho`,
`JQ_SIM_BANHO=<estado>`). Limites: gesto com dedo real a
12,5 fps, sensação de pegar cada ferramenta, som/vibração da
recusa e da sacudida e água fria com clima real só provam na
placa pareada; roteiro em `../docs/roteiro-de-teste.md`.

## Estudar interativo (31/12/2026, mockup aprovado pelo Ti)

Sem commit nesta etapa (aguardando o "Sobe pro GitHub" do Ti).
Cena própria na sala de aula desenhada por código (parede,
barrado, piso, janela, cartaz ABC, relógio, livros, globo, lousa,
mesinha, caderno e lápis; zero sprite novo), no molde do
Comer/Dormir/Banho. Lição de 5 perguntas com 3 cartas (únicas
opções de toque + voltar padrão) e matéria por lição em rodízio,
nunca repetindo a anterior: contas (somas até 5 com jabuticabas
pra contar), cores (achar a cor do quadro), figura igual
(estrela, coração, osso, bola, casa) e ABC (A de Árvore até E de
Estrela, letra grossa por segmentos). Acerto: orelhas em pé,
carta verde, resposta voa da carta até a lousa em arco, +4 e
corações sobem, pontinho de progresso acende; toques ignorados
na comemoração (~1,2 s). Erro: cabeça entorta (inclinação por
faixas, só soma/divisão na caixa do sprite — rotação custaria
seno/cosseno por pixel), DE NOVO!, carta treme e apaga sem X,
mesma pergunta, sem punição. Fim: nota 5–10 (2 pontos de
primeira, 1 depois de errar), estrelas 9–10/7–8/5–6, dica
PARABENS!/MUITO BEM!/APRENDI!, número sobe e estrelas acendem
uma a uma; qualquer toque volta e reentrar mostra a mesma nota.
Regras (decisões do Ti): saber +4 por acerto inclusive após erro
pelo evento separado `JQ_EV_STUDY_HIT`, energia −8 uma vez por
lição no 1º acerto pelo `JQ_EV_LESSON`; `JQ_EV_STUDY` e
`jq_quiz_t` intactos. Anti-farm com sessão fora da cena
(`jq_estudar.h`): sair/reentrar retoma pergunta, progresso e
carta apagada sem repagar; nova lição só quando o saber cair 4
do fechamento. Contador de lições +1 por lição, −1 a cada
30 min, zera ao dormir; com 3, recusa cabeça cheia. Energia
<20 abre a cena com cochilo no caderno (Brincar idem desde
01/01/2027: abre deitado); cair abaixo de 20 durante a cena não
expulsa, termina a lição. `PAGE_ESTUDAR` no redesenho animado
(12,5 fps) e no full redraw. Lógica nova em `jq_estudar.h` +
`test_estudar.c` (17ª suíte: nota, rodízio, anti-farm, limite
de 3, recusa por cansaço, +4 após erro). 17/17 suítes verdes
(`gcc -std=c11 -Wall -Wextra -Werror`), `install_v3.sh`
idempotente, build do simulador OK. Screenshots reais redondos
466×466 conferidos um a um:
`sim-estudar-{pensando,acertou,errou,nota,cansado,cheia,cores,figura,abc,voltou}-redonda.png`
(`JQ_SIM_PAGE=estudar`, `JQ_SIM_ESTUDAR=<estado>`). Limites:
toque nas cartas com dedo real, voo da resposta e cabeça torta
a 12,5 fps e som/vibração só provam na placa pareada; sessão em
RAM (reiniciar zera progresso e contador); roteiro em
`../docs/roteiro-de-teste.md`.

## Saúde e vacina interativa (31/12/2026, mockup aprovado pelo Ti)

Sem commit nesta etapa (aguardando o "Sobe pro GitHub" do Ti).
Consultório desenhado por código (parede, azulejo, piso xadrez,
cruz vermelha, quadro da vacina com data/validade, balança,
mesinha de exame; zero sprite novo), no molde da sala de aula.
Três cartas-ferramenta (máx. 3 opções + voltar): termômetro
arrastável mede em 2 s (febre em resfriado/dor de barriga, selo
laranja e colher acende; pulga/saudável sem febre, selo verde,
sem prêmio), colher arrastável até a boca (GLUP! com cartas
travadas 1 s, curado com pulinhos, corações e +40 pelo
`JQ_EV_MEDICINE` intacto, doença some; na cena a cara é feliz,
fora dela a sarcástica do núcleo fica), carimbo de vacina sem
agulha (vencida acende o carimbo e o quadro fica laranja com
"!"; medinho tremendo olhando o carimbo, PIC! de olho fechado
com estrelinhas, curativo, consolo com carinho do dedo enchendo
3 corações a 0,9 s por coração sem apagar ao parar, selo de
coragem com medalha e prêmio de 1 `JQ_EV_PET`; em dia o carimbo
apaga e tocar mostra VACINA EM DIA). Recusa do remédio sem
precisar: 1ª vez no dia vira a cara sem custo, insistir dá bico,
−5 de humor uma vez por dia (`JQ_EV_MED_REFUSE`) e colher
apagada; remédio aceito com doença ou saúde <60, pulga cura com
a mesma colher. Doenças (resfriado de cachecol, pulguinhas
pulando, redemoinho verde na barriga) tiram −1 de saúde a cada
30 min com piso 30 (`JQ_EV_ILL_DRAIN`): ele nunca morre, sem
fim de jogo. Sorteio 1x/dia (3% com vacina em dia, 20% vencida,
uma doença por vez), validade de 30 dias. Anti-farm persistente
na chave própria `juquinha/saude` (`jq_saude.h`; simulador:
arquivo `.saude` ao lado de `JQ_SIM_SAVE`), sem tocar no
`jq_save_t` de 48 bytes: doença, vacina, consolo pendente e
recusa do dia salvos; save antigo sem a chave começa sem doença
e com 30 dias de folga; sem relógio não vence nem sorteia e a
vacina tomada sem hora é datada quando a hora chegar; relógio
voltando ajusta a data; desligado, no máximo 1 sorteio e 1 dia
de dano na volta. O +40 a cada entrada da Saúde antiga deixou
de existir; o bloco Saúde de `test_care_scenes.c` virou o novo
fluxo (toque não aplica remédio). Eventos novos no fim do enum
(`JQ_EV_MED_REFUSE`, `JQ_EV_ILL_DRAIN`, `JQ_EV_VACCINE`).
`PAGE_SAUDE` no redesenho animado (12,5 fps) e no full redraw.
Lógica nova em `jq_saude.h` + `test_saude.c` (18ª suíte:
vencimento, sorteio 1x/dia e chances, piso 30, recusa,
anti-farm, save antigo de 48 bytes, relógio ausente). 18/18
suítes verdes (`gcc -std=c11 -Wall -Wextra -Werror`),
`install_v3.sh` idempotente, build do simulador OK. Screenshots
reais redondos 466×466 conferidos um a um:
`sim-saude-{saudavel,vencida,resfriado,pulga,barriga,medindo,febre,colher,curado,recusa,medinho,pic,consolo,selo,em-dia}-redonda.png`
(`JQ_SIM_PAGE=saude`, `JQ_SIM_SAUDE=<estado>`). Limites: arrastar
ferramenta e carinho do consolo com dedo real a 12,5 fps,
som/vibração e NVS/relógio reais só provam na placa pareada;
roteiro em `../docs/roteiro-de-teste.md`.

## Brincar interativo (01/01/2027, mockup aprovado pelo Ti)

Sem commit nesta etapa (aguardando o "Sobe pro GitHub" do Ti).
Última das 6 cenas do Cuidar. Pomar reaproveitando os fundos
reais `jq_bg_home_dia/noite` e o céu vivo da Home (entardecer,
noite — ele fica acordado na cena —, frio com fumacinha, calor
de língua de fora); chuva (`ENV_CHUVA`) vira dentro de casa com
`jq_bg_luzes`, bola de meia e escorregão no tapete na volta, e
o tempo mudando no meio só troca o cenário depois da jogada.
Três cartas (máx. 3 opções + voltar): bola, corda e fruta;
durante a jogada as cartas somem, só o voltar; título pílula
curta no topo. Bola: arrastar/peteleco lança, toque simples
também lança e lance fraco vai mais perto e ele busca igual;
corrida em profundidade sem sprite novo (de costas encolhendo
com poeira, sem rosto, creme vira cor do pelo, medalha
escondida; pegou lá longe vira de frente com a bola na boca;
volta crescendo e quicando; entrega com pulo e corações). Cabo
de guerra: segurar o punho e puxar, 3 s somados enchem 3
estrelas, soltar não perde o puxado; fim com a corda escapando,
ele quase cai e ri; cabeça sacudindo por deslocamento por linha
(como no Estudar) e corpo achatando no puxão. Pega a Jabuticaba
integrado (`jq_catch_*` intacto, `test_games.c` sem mudança):
ele anda pra baixo da fruta, fruta tocada voa até ele (nhac),
placar no fim; partida de 8 frutas vale 3 jogadas. Corpo novo
sem sprite novo: galope com pulo, estica-e-achata e patas
alternando por faixa; deitado com cabeça descendo, corpo
achatado/alargado, rabo recolhido e patas por código; linha de
origem calculada uma vez por linha, não por pixel; corrida só
em profundidade, nunca de perfil. Regras: jogada = 1 bola
entregue ou 1 cabo completo; por jogada carinho +2, energia
−2, humor +4 pelo evento novo `JQ_EV_PLAY_TURN` no fim do enum
(`JQ_EV_PLAY` fica, nenhum teste usa; partida de jabuticaba
paga 3 jogadas: +6/−6/+12, o +6 era +8, mudança aprovada). Na
10ª jogada seguida faz festa e deita cansado de língua de fora;
contador zera dormindo ou após 30 min sem brincar. Energia <20
(`jq_dormir_too_tired`) a cena abre com ele deitado, sem custo
nem punição — mudança aprovada: o botão Brincar passa a abrir a
cena, como o Estudar (o `SEM BRINCAR` na tela Cuidar acabou).
Anti-farm: paga só no fim da jogada; sair/voltar mantém etapa,
contador e partida sem pagar de novo; sessão em RAM
(`jq_brincar.h`), save não muda. `PAGE_BRINCAR` no redesenho
animado (12,5 fps) e no full redraw. Lógica nova em
`jq_brincar.h` + `test_brincar.c` (19ª suíte: etapas da
bola/cabo/fruta, pagamento único, 10 jogadas, zerar dormindo e
em 30 min, reentrada, energia baixa, lance fraco, cabo
soltando, chuva travada e escorregão). 19/19 suítes verdes
(`gcc -std=c11 -Wall -Wextra -Werror`), `install_v3.sh`
idempotente, build do simulador OK. Screenshots reais redondos
466×466 conferidos um a um:
`sim-brincar-{esperando,peteleco,correndo,pegou,voltando,entregou,cabo,soltou,jabuticaba,nhac,fim,festa,cansado,recusa,chuva,escorregao,noite,calor}-redonda.png`
(`JQ_SIM_PAGE=brincar`, `JQ_SIM_BRINCAR=<estado>`; chuva/noite/
calor com `JQ_SIM_ENV`/`JQ_SIM_TIME`/`JQ_SIM_TEMP`). Limites:
peteleco e segurar a corda com dedo real a 12,5 fps,
som/vibração e custo por frame só provam na placa pareada;
sessão em RAM (reiniciar zera contador e jogada); roteiro em
`../docs/roteiro-de-teste.md`.

## Menu Cuidar: visual e som (01/01/2027)

- Dormindo, só o Dormir fica aceso e vira `ACORDAR`; tocar nos outros
  faz um "hum-hum" baixo.
- Nomes maiores, em pílula escura; os de baixo puxados para o centro.
- Ícone do Estudar é um lápis. Carente, faz carinha de dodói sem choro
  (só no Cuidar).
- Sons novos: toque nos botões, "au au" no carinho, "hum-hum" e bocejo.
  No cuidado, o clique e o buzz dos fidgets viram sons macios.
- Configs > `Sons` cala também o Cuidar.
- Dois sons seguidos entram na fila (`jq_sndq.h`), então a vitória do
  Estudar não se perde.
- Fidgets só soam e vibram quando estão na tela.

## Ele pedindo as coisas (02/01/2027)

- Na Home, necessidade abaixo de 60 vira balãozinho de pensamento
  com a mesma bolinha do Cuidar (cor e ícone): fome, sono, sujeira,
  carinho, dodói e tédio (bola). Um pedido por vez; vence o menor
  valor, empate na ordem dodói, fome, sono, sujeira, carinho, tédio,
  e o atual só perde a vez pra outro 10 pontos abaixo.
- Não pede o que a cena recusaria (refeição fechada, banho já pago,
  brincar cansado ou depois das 10 jogadas). Carinho e tédio dividem
  o `affection`: 30–59 traz a bola, abaixo de 30 pede coração; depois
  do carinho atendido, a bola espera 10 min. Doença com saúde alta
  conta como 59. Estudar não gera pedido.
- Balão fica 60 s, some quieto e lembra mudo a cada 30 min. Som
  baixinho uma vez ao nascer (mínimo 10 min entre sons), sem som das
  22h às 6h, dormindo não pede e fora da Home não acende a tela.
  Tocar no balão abre a cena certa; carinho é ali mesmo (+12). Com
  pedido na tela, o balão ocupa o lugar da Lua (toque dela some
  junto). Precisando de cuidado, carinha abatida sem choro na Home e
  na tela apagada; bronca continua com a reação de sempre.
- Sons novos por código (`JQ_SND_PED_*`, sono reusa o bocejo), metade
  da amplitude dos sons do Cuidar, respeitando Configs > Sons.
  Lógica pura em `include/jq_pedidos.h`; save não muda (RAM).
- 21/21 suítes verdes (`gcc -std=c11 -Wall -Wextra -Werror`, nova
  `tests/test_pedidos.c` com 50 checks), `install_v3.sh` idempotente,
  build do simulador OK. Screenshots reais redondos 466×466:
  `sim-pedidos-{fome,sono,sujeira,carinho,dodoi,tedio,chuva,noite,sem}-redonda.png`
  (`JQ_SIM_PAGE=home`, `JQ_SIM_PEDIDOS=<pedido>`; chuva/noite com
  `JQ_SIM_ENV`/`JQ_SIM_TIME`). Limites: ouvir os sons, custo por
  frame e toque no balão com dedo real só provam na placa; reiniciar
  pode soar um pedido uma vez de novo. Roteiro em
  `../docs/roteiro-de-teste.md`; mockup em
  `../docs/mockups/pedidos/mockup_pedidos.md`.
