# sp32-project — Juquinha Gadget / Caramelo Virtual (firmware ESP32-S3)

Firmware customizado do **Juquinha**: agente pessoal de IA **e**
bichinho virtual, os dois juntos — é o coração do projeto. O software
se chama **Caramelo Virtual** (batizado em 29/12/2026; o aparelho
continua Juquinha), sobre o **SDK oficial Muse Gadgets da Meta**
(`meta/muse-gadget-sdk`, Apache-2.0), para a placa Waveshare
ESP32-S3-Touch-AMOLED-1.75 (tela redonda AMOLED 466×466).

**Estado (30/12/2026):** hardware comprado em 29/12 (placa, microSD
32 GB, conectores, módulo de vibração), entrega estimada
10–16/01/2027; case TamaPoke Clean vermelha e branca impressa.
Desenvolvimento e validação no simulador desktop do SDK, com
**16 suítes de teste verdes**; o firmware próprio ainda não é um
arquivo gravável — primeiro grava-se o firmware oficial pelo gravador
do SDK, pareia, e só então o nosso pelo mesmo USB-C. Movimento real
(inclinar/chacoalhar), som, vibração, bateria e fluidez só provam na
placa. Série de vídeos "Caramelo Virtual" no Instagram
@virtualcaramelo, capítulo a capítulo.

## Hardware

- **Waveshare ESP32-S3-Touch-AMOLED-1.75 Standard** (sem caixa, sem C):
  ESP32-S3, 16 MB flash, 8 MB PSRAM octal, AMOLED redonda 466×466 touch,
  microfones duplos, alto-falante, **slot microSD/TF**, conector de bateria
  MX1.25 3,7 V. (A 1.75C de alumínio é outra placa: 32 MB flash, sem SD.)
- microSD 32 GB comprado junto (FAT32; evitar 64/128 GB exFAT).
- Bateria LiPo 102540 3,7 V: compra deixada pra perto da chegada da
  placa; conferir proteção, conector e polaridade (foto da ligação)
  antes de plugar.
- Case **TamaPoke Clean** (MakerWorld 3483412) vermelha e branca,
  impressa, com vão pra bateria 102540. Problema aberto: montada, só
  o botão PWR fica acessível — sem acesso mostrado pro BOOT nem pro
  USB-C; decisão entre ajustar a case, remapear ou imprimir outra.
- Módulo de vibração comprado: o motorzinho provavelmente sai da
  plaquinha pra caber, ligado com transistor, nunca direto no pino.

## Base: o que o SDK oficial já dá (verificado no código, 24/12/2026)

Snapshot do SDK em `sdk/` (tarball da branch main, 24/12/2026; git clone
falhou por rede, baixar de novo quando for compilar pra pegar o atual).

- **Perfil da nossa placa: `s3n`** em `sdk/esp32/tools/muse/board.sh`
  (`profile=waveshare-s3-175`, target esp32s3). O perfil `s3` é a 1.75C —
  não confundir. Config: `sdk/esp32/devices/sdkconfig.muse-waveshare-s3-175`
  (16 MB flash, PSRAM octal 80 MHz, power management/light sleep).
  Board driver compartilhado com a 1.75C:
  `sdk/esp32/components/muse/boards/board_waveshare_s3_175c.c`
  (diferenças via `CONFIG_MUSE_BOARD_WAVESHARE_S3_175`).
- **UI LVGL completa**: avatar animado, push-to-talk (segurar ≥250 ms,
  pré-roll de mic de 400 ms), legendas da resposta, settings, pareamento.
- **Áudio**: mic + alto-falante cabeados; nota de voz → Muse transcreve e
  responde **em texto** por padrão. Resposta falada é opt-in:
  `start_tts` em `sdk/esp32/components/muse/muse_chat_session.cpp`
  (decoder MP3, speaker e volume já prontos) ou chamada de voz ao vivo
  experimental `CONFIG_MUSE_REALTIME_VOICE` (full UI + PSRAM).
- **Sem palavra de ativação** (decisão de 27/12/2026): escuta ativa
  gastaria bateria com o mic ligado o tempo todo, então o projeto usa
  só push-to-talk — segurar o botão BOOT da 1.75 pra falar, soltar pra
  enviar. O SDK até tem wake word opt-in, mas não compilamos com ela.
- **Wi-Fi + pareamento Muse**: token SDK (`mgst_...`) de
  gadgets.muse.ai/settings/sdk-tokens; pareia no app Muse
  (Settings > Devices > Developer mode > Add Device).
- **Simulador desktop** em `sdk/esp32/simulator/` — roda a UI e o avatar
  sem placa, com screenshots scriptados. É onde a gente desenvolve a cara
  do Juquinha antes da placa chegar.
- `sound.play`: Muse toca MP3 (até 512 KB / 30 s) no alto-falante.
- Comandos customizados: anunciar em `link.register`, tratar em
  `sdk/esp32/main/app.c` (guia em `sdk/esp32/AGENTS.md`).

## O que a gente constrói por cima

1. **UI pixel art 8 telas aprovadas** (24/12/2026): Home/Pet (pomar),
   Escuta (escritório), Navegação (noite, atalhos vaga-lume), Agenda,
   Luzes/Casa, Clima, Respondendo/Falando, AOD. Swipe entre cenários,
   toque longo pra falar, carinho deslizando. Cenário pré-desenhado no SD
   + sprite animado por código (20–30 fps), cenário muda com a hora.
2. **Juquinha vivo por código**: expressões/emoções computadas (feliz,
   sarcástico, puto, chorando, dormindo, ouvindo de orelha em pé),
   piscar/respirar/abanar rabo. Sem imagem estática como rosto.
3. **Personalidade**: humor por fome/sono/carinho/bronca, IA respondendo
   no mesmo tom, memória de convívio. Quase humano na mesa.
4. **Lip-sync PT**: boca por envelope de volume do áudio + 3–4 visemas
   (fechada, entreaberta, aberta, redonda ô/u).
5. **AOD preto AMOLED**: só a face + relógio âmbar, brilho baixo,
   deslocamento anti burn-in, expressões por hora.
6. **Escuta só no botão**: sem palavra de ativação, pra economizar
   bateria — segurar o BOOT abre a tela de Escuta, soltar envia.
7. **SD**: assets (cenários, sprites), MP3 no alto-falante/fio (fone
   Bluetooth não rola: ESP32-S3 é só BLE, sem A2DP), TamaPoke/Pokédex
   como firmware alternativo (um firmware por vez, troca regravando).
8. **Casa/PC**: luzes Smart Life (travado em Tuya IoT + QR) e ponte
   segura pro PC — projetos à parte, depois.
9. **Bichinho virtual (visual v4–v8, 27/12/2026)**: pomar em camadas
   com ambiente animado, calendário com data real, sprite 8-bit com
   rosto desenhado por código e transição entre humores, tela Cuidar
   (comer/banho/brincar/estudar/saúde/dormir com barrinhas de
   necessidade), memória persistida do bichinho (NVS na placa) e
   minijogos Pega a Jabuticaba e Continhas e cenas próprias de
   Comer (cardápio variado com torta, bocada animada e som de nhac),
   Banho (escovinha, espuma onde esfrega, bolhas que estouram e
   enxágue), Saúde e Dormir. Convive com os 12
   fidgets anti-celular e o módulo de som. Detalhe e limites em
   `custom/README.md`.
10. **Balão com a resposta real do Muse (v9, 27/12/2026)**: a legenda
    que o SDK recebe vira balão de fala desenhado pelo renderer nas
    telas Escuta/Respondendo (`jq_caption.h`: UTF-8 dobrado pra fonte
    3×5 sem acento, quebra em linhas e páginas que viram a cada
    3,5 s); a tela segura o balão um tempo depois da fala pra dar pra
    ler. O balão fixo da arte saiu das cenas. Limite honesto: no
    simulador a legenda é de teste (scenario/`JQ_SIM_CAPTION`);
    resposta de verdade só prova com a placa pareada.
11. **Fidgets 8-bit coloridos (v10, 27/12/2026)**: cada fidget ganha
    cor própria em bloco 2×2 sobre o preto, menu direto (atalho abre o
    menu de ícones, sem tela intermediária; último item é VOLTAR),
    aba de voltar na borda esquerda, cortes corrigidos (zíper sobe,
    Newton não sai do círculo, parede do labirinto desenhada) e o
    Apertar mostra o Juquinha de verdade, com a bochecha amassando e
    humor reagindo. Som dos fidgets ligado no alto-falante pelo
    caminho de sons de app do SDK (`muse_voice_play_sound`, com
    `CAPABILITIES_REGISTRY` ligado pelo `install_v3.sh`) e vibração
    por evento (`jq_haptic.h`, motor no GPIO16 via transistor).
    Limites: som e vibração só provam na placa; no simulador a
    vibração registra com `JQ_SIM_HAPTIC=1`. São 11 fidgets +
    VOLTAR no menu.
12. **Atividade, popup de dado e sono de bateria (28/12/2026)**:
    cartel com o estado do SDK e cronômetro nas telas de conversa
    (OUVINDO/PENSANDO/FALANDO/ERRO — sem nome de ferramenta, que o
    SDK não expõe), popup grande quando a resposta traz preço,
    horário, percentual ou número com unidade (toque dispensa) e
    sono econômico após 30 s sem interação: preto puro, relógio
    grande, bateria e "TOQUE PRA ACORDAR" (o AOD manual da luinha
    continua). Na bateria, o corte de energia aos 150 s só acontece
    na placa. Lógica pura em `jq_status.h`, com testes. A cara
    acompanha o estado: ouvindo de orelha em pé e olho atento,
    pensando de olho pra cima/lado com pontinhos, falando com a boca
    no lip-sync e erro puto/confuso com selinho "!" — transição
    suave entre estados, humor do bichinho mandando fora da conversa.

13. **Toque pra calar (28/12/2026, parceiro Claude)**: tocar na tela
    durante a resposta interrompe a fala (ou o pensando), fecha o
    balão e volta pra Home. A dica "TOQUE PRA CALAR" abaixo do
    balão aparece só nos primeiros 4 s de cada turno (fade de
    0,5 s) e some sozinha; o gesto vale o tempo todo. Na placa, o
    `install_v3.sh` liga o hook `juquinha_hush()`
    num aperta-e-solta do botão de falar do SDK; o toque curto
    (<250 ms) é descartado como fala, então não abre gravação vazia.
    Legenda atrasada da resposta calada não reabre o balão. Roteiro
    de teste na placa em `docs/roteiro-de-teste.md`. Limite:
    interrupção de verdade só prova com a placa pareada.

14. **Ícone de bateria na Home e no AOD (28/12/2026, v11 do
    parceiro Claude)**: pilha 8-bit sob o relógio da Home e
    esmaecida no AOD manual — verde normal, vermelha com 20% ou
    menos, azul carregando; sem leitura do SDK, não desenha (não
    inventa número). A tela de sono já mostrava ícone + percentual
    e ganhou a mesma semântica de cor. O descanso e o toque pra
    calar da v11 não foram duplicados: já existiam aqui (sono de
    bateria e item 13). Lógica pura `jq_battery_state()` em
    `jq_status.h`, com testes.

15. **Céu vivo contínuo (28/12/2026, parceiro Claude)**: a hora
    move o sol (6h–18h) e a lua (18h–6h) em arco pelo pomar,
    alvorada 5h30–6h30 e entardecer 17h30–19h misturam dia/noite
    com alaranjado por volta das 6h e das 18h, nuvens de tempo bom
    passeiam e a chuva tem começo e fim (nuvens chegam primeiro,
    gotas engrossam; na saída a chuva para antes das nuvens irem,
    ~30 s cada passagem). Lógica pura em `jq_sky.h`
    (`jq_sky_night/warm/body/step_wet`), teste `test_sky.c`
    (12 suítes verdes). A arte do pomar foi regenerada sem sol/lua
    baked e com máscara do céu (`jq_sky_mask`), pra o astro passar
    atrás da serra. Screenshots `custom/sim-ceu-{05,06,12,18,20}h-redonda.png`.

16. **Tela de carregamento (28/12/2026, desenho do Ti)**: plugou o
    cabo, cai numa tela preta AMOLED com aro grosso preenchido em
    volta da tela, pontas arredondadas e cor viajando ao longo da
    barra — vermelho no começo, laranja, amarelo e ponta verde no
    cheio — com o percentual pequeno embutido na linha do aro no
    topo, sem texto nem relógio. O Juca fica mais ativo conforme
    carrega: sonolento de olhos fechados com pouca carga, acordando
    no meio, acordado aos 70% e olho esbugalhado ativão a 100%
    (orelha acompanha: caída → neutra → em pé), com movimento leve
    contínuo (respiração/balanço + deslocamento anti burn-in do
    AOD, ritmo e amplitude crescendo com a carga) pra não marcar a
    tela. Não interrompe conversa, fidget, jogo nem cena de
    cuidado — espera voltar pra uma tela calma; toque volta pra
    Home e não reentra até desplugar/replugar; desplugou sai;
    a 100% no cabo fica até toque/desplugar. Sem leitura de
    percentual, só o trilho apagado e a cara sonolenta, sem número
    inventado. Lógica pura em `jq_status.h`
    (`jq_charge_frac/color/decide`) e `jq_face.h`
    (`jq_face_for_charge`), asserts em `test_status.c` (12 suítes
    verdes). Screenshots `custom/sim-carregando-{15,70,100}-redonda.png`
    (`JQ_SIM_PAGE=carregando JQ_SIM_BATTERY=<pct>`); a entrada pelo
    cenário do simulador (`battery=70 usb=true charging=true`)
    também foi provada. Limite: detecção real do cabo, toque e
    percentual só provam na placa pareada.

17. **Tela Clima por condição (28/12/2026, pedido do Ti)**: a tela
    de clima varia com o dado real do Open-Meteo — sol (solzão com
    raios e Juca de óculos de sol), nublado (cinzento, nuvenzonas
    cobrindo o sol), chuva (nuvens carregadas, gotas animadas e
    guarda-chuva aberto) e noite (lua crescente e estrelas).
    Seleção pura `jq_clima_scene()` em `jq_sky.h`: chuva manda mesmo
    à noite, depois noite (`is_day`, ou relógio se faltar), nublado
    de dia, resto sol; sem rede mantém a arte base com "SEM REDE"
    na plaquinha. Plaquinha de dados e título não tingem, pra
    legibilidade em todas. Screenshots
    `custom/sim-clima-{sol,nublado,chuva,noite}-redonda.png`
    (`JQ_SIM_PAGE=clima JQ_SIM_CLIMA=<variante>`, com dado de
    exemplo e sem rede). Limite: dado real só prova na placa.

18. **Navegação Home/Menu (28/12/2026, desenho do Ti)**: Home limpa
    sobre a arte original do pomar céu vivo intacta — só duas
    bolinhas pequenas embaixo, mesmo estilo vaga-lume dos
    ícones: coraçãozinho 8-bit rosa (Cuidar) e Menu ao lado,
    sem escrito embaixo (toque continua generoso). O Menu tem fundo igual ao de
    fora (mesmo pomar céu vivo, chuva/vaga-lumes inclusive) e os
    mesmos ícones que ficavam na Home, maiores, em grade 2×2 —
    Agenda, Luzes, Clima, Fidgets — com título e Voltar em
    pílula. Voltar de subpágina (seta, swipe ou VOLTAR do menu de
    fidgets) retorna ao Menu quando veio dele, senão pra Home.
    Carinho no Juquinha, luinha AOD, conversa interrompendo,
    sono/carregamento (também a partir do Menu) intactos. Lógica
    pura de toque em `jq_status.h` (`jq_nav_home_hit/menu_hit/back`,
    geometria compartilhada desenho/toque), asserts em
    `test_status.c` (12 suítes verdes). Screenshots
    `custom/sim-home-nav-redonda.png` e `custom/sim-menu-nav-redonda.png`
    (`JQ_SIM_PAGE=home|menu`; `fidgets` continua abrindo o menu
    de ícones dos fidgets).

19. **Temperatura no cenário (29/12/2026, pedido do Ti)**: Home e
    Menu mudam gradual com a temperatura real (`s_wx.temp_c`).
    Frio cheio a 8 °C ou menos, sumindo aos 18 °C: cenário puxa
    azulado, Juca solta fumacinha de respiração e treme de leve.
    Entre 18 e 28 °C, cenário normal. Calor nasce depois dos
    28 °C e fica cheio aos 35 °C: cenário puxa dourado, sol com
    halo mais forte, Juca suando e de língua pra fora. Chuva e
    noite atenuam o calor; noite reforça o frio; sem dado de
    clima, nenhum efeito. Fatores puros `jq_temp_cold/heat/effect()`
    em `jq_sky.h`, asserts em `test_sky.c` (12 suítes verdes).
    Screenshots `custom/sim-temp-{8,24,38}-redonda.png` (Home às
    12h) e `sim-temp-menu-38-redonda.png` (`JQ_SIM_TEMP=<°C>`).
    Limite: temperatura real só prova na placa pareada.

20. **Menus suaves do Claude (29/12/2026, pedido do Ti)**: os
    menus novos viram os oficiais. Botões e ícones redondos
    coloridos em alta resolução (distância com sinal, degradê,
    brilho, sombra e aro) na Home, Menu, Cuidar e Fidgets, com
    entrada em leve pulo e flutuação. Menu ganha céu próprio por
    hora (gradiente, sol/lua, estrelas, nuvens, serras e chuva);
    Cuidar mostra anel de status ao redor de cada ação e corrige
    a posição do Juca; fidgets ganham uma cor por brinquedo.
    Temperatura e nublado reais continuam tingindo/fechando o céu
    do Menu, cujo Voltar é bolinha suave igual à do Cuidar — só a
    setinha pra esquerda, sem escrito (pedido do Ti em 29/12/2026).
    Popup de dado fica por cima dos botões e a amostra
    por célula do SDK enxerga a camada nova. Lógica pura em
    `jq_ui.h`, asserts em `test_ui.c` (13 suítes verdes).
    Screenshots `custom/sim-menus-suaves-{home,menu-dia,menu-noite,cuidar,fidgets}-redonda.png`.
    Limites: FPS e resposta ao toque na placa só provam com
    hardware; animação de apertar quase não aparece no fluxo
    normal porque a navegação já acontece no toque pra baixo.
21. **Menu 5 bolinhas + Configs (29/12/2026, desenho aprovado
    pelo Ti)**: Menu com
    5 bolinhas do mesmo tamanho alinhadas 3+2 (Agenda, Luzes,
    Clima, Fidgets, Configs com engrenagem cinza suave), ícones
    sem mudar e voltar em bolinha separada embaixo. Tela Configs
    rolável arrastando, cartões escuros sobre o céu dos menus
    suaves, chamando `muse_settings_*` de verdade: tempo de tela
    (stepper nunca/10 s/30 s/1/2/5 min), dormir quando carregado,
    brilho (slider 10–100), volume (slider 0–100), alto-falante,
    Wi-Fi (status + toggle; tocar a linha abre a lista de redes
    do scan — rede aberta conecta, rede com senha avisa pra usar
    o celular, sem teclado nesta entrega), vibração, sons dos
    fidgets (toggle próprio salvo em NVS/arquivo), Bluetooth
    (status + toggle), Bateria e
    Sobre em status. O tempo de tela do usuário manda no sono
    econômico: nunca = não dorme sozinho; timeout = entra no
    sono dele; carregado com "dormir quando carregado" desligado
    segura a tela acesa; corte de energia na bateria continua
    segurança em max(150 s, timeout + 120 s); fidget segue o
    mesmo tempo. Lógica pura em `jq_configs.h`, asserts em
    `test_configs.c` (14 suítes verdes). Screenshots
    `custom/sim-menu-5-bolinhas-redonda.png`,
    `custom/sim-configs-{topo,rolada,wifi}-redonda.png`
    (`JQ_SIM_PAGE=menu|configs|wifi`,
    `JQ_SIM_CONFIGS_SCROLL=<px lógicos>`). Limites: Wi-Fi real,
    brilho/volume/vibração na placa e toque contínuo só provam
    no hardware; no simulador o scan volta vazio e os padrões
    são os do stub (tempo 2 min, brilho 75, volume 60).

22. **Toque leve no BOOT apaga/acorda (29/12/2026, pedido do
    Ti)**: igual celular, sem quebrar o push-to-talk —
    apertar e soltar o BOOT em menos de 250 ms entra na tela de
    sono econômico em tela calma (Home/Menu/Configs e subpáginas
    Agenda/Luzes/Clima/Cuidar/Wi-Fi) e acorda pra Home dormindo
    (sono/AOD ou painel apagado pelo SDK); segurar ≥250 ms
    continua fala, soltar envia. Conversa, fidget, jogo, cena de
    cuidado e tela de carregamento não apagam no toque;
    pareamento/menu do SDK/senha/app/vídeo tomam o botão. Bordas
    da tecla física vêm do patch `JUQUINHA_BOOT_TAP` do
    `install_v3.sh` em `muse_input.c` (bench/toque na tela não
    passam), lógica pura `jq_boot_decide()` em `jq_status.h`,
    asserts em `test_status.c` (14 suítes verdes). Sem mudança
    visual (reaproveita `custom/sim-sono-bateria-redonda.png`).
    Limite: tecla, painel e tempos reais só provam na placa.
23. **Ajustes das Configs do Claude (29/12/2026)**: rolar a lista por cima da barra
    de brilho/volume não muda mais o valor (gesto só vira deslize
    com movimento horizontal claro na metade da barra; toque
    parado continua valendo), rótulos em maiúsculas alinhados sem
    corte (fonte 3×5 só legível em caixa alta; glifo do M
    corrigido), nomes claros ("Vibração geral", "Parear
    celular"), Bateria/Sobre com status embaixo do nome, e
    toque duplo pra ação que derruba a rede (desligar o Wi-Fi e
    conectar numa rede aberta pedem segundo toque em 3 s, com
    aviso "toque de novo"). Telas com texto fino (Configs,
    Wi-Fi, Navegação, Menu, Cuidar, Home) repintam inteiras via
    patch `JUQUINHA_REDRAW` do `install_v3.sh` em `muse_ui.c`,
    sem resto do quadro anterior. Lógica pura
    `jq_cfg_gesture()`/`jq_cfg_confirm()` em `jq_configs.h`,
    asserts em `test_configs.c` (14 suítes verdes). Screenshots
    `custom/sim-configs-ajustes-{topo,rolada,wifi}-redonda.png`.
    Limites: gesto/toque duplo de verdade e custo do redesenho
    total (FPS/bateria) só provam na placa.
24. **Performance (29/12/2026)**: grade lógica 233×233 calculada uma vez por linha e
    ampliada 2× (botões suaves em 466 na caixa deles), redesenho
    sob demanda (Configs/Wi-Fi parados pulam o frame por
    assinatura; Home/Menu/Cuidar inteiros no teto de 12,5 fps) e
    hoist por frame (céu/temperatura/respiração/flutuação e LUTs
    do céu dos menus calculados uma vez no render). Visual
    idêntico pixel a pixel em frame fixo (9 telas). Benchmark
    desktop frame completo: Home 52,3→4,9 ms, Home chuva
    71,5→13,0 ms, Menu 55,1→22,1 ms, Configs 47,4→19,4 ms.
    Detalhe em `custom/README.md`; FPS/bateria reais só na placa.
25. **Fidgets brancos sobre AMOLED (30/12/2026, Claude parceiro)**: os 11 fidgets em traço
    branco alta definição sobre preto puro, direção pedida pelo
    Ti, física/gestos/sons/vibração intactos. Lista de formas
    (`jq_fgdraw.h`) montada 1× por frame a partir da física e
    amostrada em 466 com borda suave; cache de linha por faixa
    (draw units em paralelo não compartilham). Gelatina no
    Apertar (molas radiais + orelhas soltas; expressões neutro/
    feliz/sarcástico/puto preservadas em traço), pêndulo no
    puxador do zíper, rastros no spinner/bolinha e som/vibração
    novos (tec por terço de volta do spinner, boing ao soltar o
    Apertar). Menu de ícones segue colorido. Fidget repinta
    inteiro no teto de 12,5 fps (linha fina branca não sobrevive
    à amostragem parcial). Benchmark desktop frame 466: bolha
    10,5 ms, bolhas 8,2, spinner 7,4, labirinto 7,2, violão 7,0,
    catraca 5,6, Newton 4,4, apertar 3,9, dino 3,1, zíper 2,6,
    bolinha 2,5. 15 suítes verdes (`test_fgdraw` nova).
    Screenshots `custom/sim-fidgets-brancos-*-redonda.png`.
    Toque/FPS/bateria reais só na placa.

26. **Fidgets com movimento (30/12/2026, Claude parceiro, sem
    commit — prints pro Ti julgar)**: inclinação de verdade na
    Bolinha e no Labirinto pelo QMI8658 da placa (0x6B no I2C;
    o SDK só o liga na 1.75C, aqui lê direto e só nessas duas
    telas — ao sair, o sensor desliga). Lógica pura em
    `jq_imu.h`: gravidade na tela com sinais/swap ajustáveis
    (`JQ_IMU_SIGN_X/Y`, `JQ_IMU_SWAP_XY`), suavização, zona
    morta e chacoalhada (tranco > 0,9 g vira impulso na
    bolinha). Dedo continua mandando: pegando/arrastando, o
    IMU não interfere. Inclinar conta como uso (não cai no
    sono). Init igual ao driver provado do SDK (WHO_AM_I=5,
    ±2 g, low-power 21 Hz). Simulador: `JQ_SIM_IMU="x,y,z"`
    em mg. 16 suítes verdes (`test_imu` nova). Screenshots
    `custom/sim-fidgets-movimento-*-redonda.png`. Eixos,
    calibragem e bateria reais só na placa (roteiro em
    `docs/roteiro-de-teste.md`).

27. **Vazamentos de energia corrigidos (30/12/2026, auditoria
    pedida pelo Ti)**: (1) IMU não fica mais ligado
    no escuro — hook `JUQUINHA_SLEEP_HOOK` no
    `muse_state_set_asleep` desliga o QMI8658 quando o SDK
    dorme com Bolinha/Labirinto abertos (o render para e não
    desligaria); inclinar agora conta como atividade também
    pro idle do SDK (`muse_input_keep_lit`, nunca acorda tela
    apagada). (2) SONO/AOD pedem o sono de verdade ao SDK
    (`muse_state_set_asleep(true)`), independente do tempo de
    tela "nunca" — "nunca" só veta o automático; gesto
    explícito (toque leve BOOT, luinha) apaga o painel de
    verdade. Corte de energia em SONO na bateria não é mais
    vetado pelo "nunca" e ganha timer próprio (no escuro o
    render não roda). Menores: `imu_off` só marca desligado
    se o I2C confirmar (senão tenta de novo), leitura do IMU
    no ritmo do sensor (21 Hz, não 25 fps), timer do motor
    de vibração armado antes de ligar o GPIO (falha = nem
    liga) e backoff na busca de clima (60 s dobrando até o
    TTL; fetch na placa continua sem implementar). Lógica
    pura nova testada: `jq_sleep_request`, `jq_imu_due`,
    backoff do cache. 16 suítes verdes, install idempotente.
    Sem mudança visual no simulador; na placa, SONO/AOD viram
    painel apagado de verdade — sono/painel/IMU reais só
    provam no hardware.

28. **Motor e bichos + Dino Bracinho (29/12/2026, planejado)**:
    separar o motor (igual pra todos) da ficha de cada bicho, em
    8 etapas marcáveis — plano em `docs/plano-motor-e-bichos.md`.
    Juquinha é o primeiro bicho da base; o segundo, de prova, é o
    **Dino Bracinho** (T-rex verde clássico, mockup 8-bit aprovado),
    porque o Tonho vai adorar. Ainda não implementado.

29. **Features futuras registradas (30/12/2026, sem implementar)**:
    *levantar pra acordar a tela* (o sensor de movimento vigiando em
    modo econômico com a tela dormindo; custo de bateria a medir) e
    *abrir coisas no PC e no tablet por voz* (pedir falado e o
    Juquinha abrir YouTube no tablet ou o mesmo vídeo no Chrome do
    computador — descobrir o caminho: o pedido sai do gadget, chega
    no agente e ele executa nos aparelhos, sem servidor de IA
    próprio).

## Como compilar e gravar (resumo; detalhe em docs/instalacao.md)

- **Jeito fácil (firmware oficial, sem compilar)**: web flasher
  https://meta.github.io/muse-gadget-sdk/ no Chrome/Edge desktop,
  placa no USB-C (cabo de dados!), escolher
  **Waveshare ESP32-S3-Touch-AMOLED-1.75**, instalar, colar o token
  quando pedir. Sem wake word nessa imagem.
- **Nosso firmware (compilado)**: ESP-IDF **v6.0.3** (só essa versão),
  token fora do repo em `~/.config/muse-gadgets/sdkconfig.sdk_token`,
  `tools/muse/board.sh build s3n` e
  `tools/muse/board.sh flash s3n PORT` (USB nativo: `/dev/ttyACM*` no
  Linux, COM no Windows). Build/flash documentados pra macOS/Linux;
  Windows via instalador Espressif + shell do ESP-IDF (não documentado
  pela Meta) ou Docker `espressif/idf:v6.0.3`.
- **Pareamento**: app Muse > Settings > Devices > Developer mode
  (Allow community devices) > Add Device > `MuseGadget-XXXXXX`,
  confirmar no aparelho. Verde = conectado.

## Estrutura

```
sp32-project/
  README.md          este arquivo
  docs/              instalação passo a passo, arquitetura, roadmap
  sdk/               snapshot do SDK oficial (referência; não editar à mão
                     sem registrar — customizações vão em custom/ e são
                     aplicadas como patch/overlay documentado)
  custom/            nosso código (UI, sprite, emoções, lip-sync, AOD)
  assets/            cenários e sprites pixel art (fonte + exportado pro SD)
```

## Riscos honestos

- SDK é projeto experimental "as-is" da Meta: pode mudar ou parar;
  token é pessoal/não comercial, até 50 aparelhos.
- Flash errado pode exigir recuperação pelo cabo (BOOT + RESET);
  reversível pro firmware de fábrica.
- Push-to-talk, microfone e alto-falante ainda não comprovados na
  placa de verdade (só simulador e SDK).
- Bateria de 500 mAh: mesa na tomada é o uso principal; bolso é bônus.
