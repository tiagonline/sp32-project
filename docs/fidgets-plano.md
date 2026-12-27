# Fidgets — plano (antes de desenvolver)

Pedido do Ti em 25/12/2026: fidgets anti-celular no Juquinha Gadget,
**fazendo o plano primeiro**, visual **branco sobre tela preta AMOLED**
(fundo preto puro, elementos brancos — estilo AOD, economia de bateria).
Este documento é só o plano: nenhum código foi escrito ainda. Depois da
aprovação do Ti, desenvolve em fases com screenshot real de aprovação.

Contexto: placa Waveshare ESP32-S3-Touch-AMOLED-1.75 Standard (tela
redonda 466×466, touch), firmware sobre o SDK oficial Muse Gadgets,
núcleo portátil em `custom/` (personalidade, 8 telas, lip-sync, AOD,
weather), renderer fullscreen v3 com atalhos tocáveis vaga-lume na Home
(Agenda/Luzes/Clima + lua do AOD), simulador `w175`.

---

## 1. Quais fidgets entram

### V1 (recomendado): bolha pra estourar + apertar o Juquinha

- **Bolha pra estourar** — o clássico anti-ansiedade. Grade de bolhinhas
  brancas sobre preto; toca, estoura, nasce outra. Zero regra, zero
  placar obrigatório, funciona com um dedo só, sem olhar muito.
- **Apertar o Juquinha** — aperta a bochecha da face branca em linha
  (contorno) sobre preto; ele faz careta, reclama se apertar demais
  (personalidade puto/sarcástica que o Ti aprovou), amolece com carinho
  devagar. É o fidget que só existe neste gadget — vira identidade e,
  quando pronto, vídeo.

Por que esses dois primeiro: são os que menos dependem de hardware
incerto (só touch), os que melhor combinam com branco-sobre-preto, e um
é genérico-relaxante enquanto o outro é personagem. Juntos já dão o
"modo fidget" completo pra aprovar a sensação.

### V2 (desenvolvida em 25/12/2026): spinner + corda de violão + catraca

Atualização de 25/12/2026, depois dos mockups 01–05: o Ti **rejeitou
desenhar na tela** ("esse de desenhar eu não quero não") — fora do
plano, sem voltar sem ele pedir. No lugar entraram duas ideias dele:

- **Spinner** — gira com o dedo, física simples (velocidade angular +
  atrito), Juquinha fica tonto se girar demais. Branco em linha sobre
  preto fica lindo e gasta pouquíssima bateria.
- **Corda de violão** — seis cordas verticais brancas sobre preto
  (mi, lá, ré, sol, si, mi); passar o dedo toca cada corda, que vibra
  ondulando na tela e soa a nota de verdade; arrastar de uma vez faz
  rasqueado/acorde. Juquinha em linha branca do lado curtindo de olho
  fechado; se desafinar, careta. Mockup: `mockups-fidgets/06-violao.png`.
- **Catraca** — referência que o Ti mandou:
  roda dentada branca sobre preto, lingueta (pawl) em cima clicando
  nos dentes; girar arrastando faz o barulhinho de catraca ("tec" a
  cada dente, zumbido se girar rápido), Juquinha no centro reagindo
  ao giro (olho em espiral se exagerar). Mockup:
  `mockups-fidgets/07-catraca.png`.

Menu Fidgets atualizado com os 5 atalhos (bolha, apertar, spinner,
violão, catraca — sem desenhar): `mockups-fidgets/08-fidgets-menu-v2.png`.

Requisitos do Ti pra V2 (25/12/2026): spinner com inércia igual ao
real — inclusive frear com o dedo em cima girando, sem parar seco —,
corda com vibração de verdade e catraca fluida com boa sensação ao
passar pelo pino. Implementado no simulador com testes de física
(inércia, freio do dedo, amortecimento da corda, tec por dente) e
screenshots reais; detalhe no `custom/README.md`. Som de nota/tec
ainda é evento do núcleo, falta ligar no SDK. Push só com o Ti
mandando.

### Bolinha solta (aprovada pelo Ti em 25/12/2026)

Pedido do Ti: "tem um fidget q eh uma bolinha solta que funciona com o
sensor de movimento .. se movimenta rápido ela fica batendo nos cantos
da tela e rebatendo até ir perdendo a velocidade". Mockup aprovado
antes do código: `mockups-fidgets/09-bolinha.png` (bolinha branca
brilhante dentro da arena circular, rastro fantasma em arco, faisca no
contato com a borda, branco sobre preto, sem doguinho).

Desenvolvido no simulador: física 2D no núcleo testável
(`jq_ball_*` em `custom/src/fidget.c`) — gravidade/inclinação,
colisão com a parede circular, quique amortecido (restituição 0,82 +
atrito de parede/rolamento) perdendo velocidade até repousar no ponto
mais baixo, rastro fantasma, evento `JQ_FG_BOUNCE` por quique forte.
Menu Fidgets virou hexágono com o 6º atalho Bolinha.

**Na placa depende do IMU**: a gravidade/inclinação de verdade vem do
sensor de movimento (acelerômetro/giroscópio) da Waveshare
ESP32-S3-Touch-AMOLED-1.75 — a ficha diz que tem IMU, mas só confirma
com a placa na mão, ligando a leitura em `jq_ball_set_tilt()` e o
chacoalhar em `jq_ball_shake()`. No simulador, arrastar inclina a
"mesa" (gravidade segue o deslocamento, soltar volta ao normal) e
arrastar rápido/chacoalhar dá impulso na bolinha.

### Labirinto circular (prototipado em 25/12/2026, ideia da foto de referência)

Pedido do Ti com foto de referência: labirinto de anéis concêntricos
luminosos sobre preto, bolinha pequena rolando pelos corredores até o
centro, inclinar o aparelho (giroscópio) move a bolinha. Mockup
primeiro: `mockups-fidgets/10-labirinto.png` (branco/preto, sem
doguinho, alvo no centro, bolinha no anel externo embaixo igual à foto).

Protótipo no simulador: núcleo `jq_maze_*` em `custom/src/fidget.c` —
5 paredes (82 fechada + 66/50/34/18 com abertura de ~19px de arco,
vizinhas não alinhadas), bolinha r=5,5 com gravidade/inclinação,
colisão radial dos dois lados do corredor + quina redonda nas pontas
da abertura, quique curto (restituição 0,32) com evento de tec na
batida forte, subpassos pra não atravessar parede. Chegar ao centro
(distância < 8): evento `JQ_FG_WIN`, comemoração de 1,8 s (anéis
expandindo, faíscas, "CHEGOU!"), nível sobe e nasce labirinto novo
(variação por seed, aberturas novas). Menu Fidgets virou grade 3+3+1
com 7 atalhos (labirinto embaixo, ícone anéis+bolinha).

**Na placa depende do IMU**: a inclinação de verdade vem do sensor de
movimento (acelerômetro/giroscópio) da Waveshare 1.75 — ficha diz que
tem, confirmar com a placa na mão e ligar a leitura em
`jq_maze_set_tilt()` (mesma entrada da bolinha solta). No simulador,
arrastar inclina a "mesa". Screenshot real:
`custom/sim-fidget-labirinto` (+ `-redonda`) e menu novo.
Overrides: `JQ_SIM_PAGE=labirinto`, `JQ_SIM_FIDGET=labirinto`.
Push só com o Ti mandando.

### Zíper que se puxa com o dedo (prototipado em 27/12/2026)

Dos 6 fidgets novos do preview de 26/12 (molécula girando,
balõezinhos, zíper, engrenagem, pontinhos que se juntam, carinha que
segue o dedo), o zíper foi o primeiro a prototipar de verdade no
simulador — recomendação por ser só toque (não depende de IMU, ao
contrário de bolinha/labirinto), tátil e anti-celular. O Ti ainda
não declarou o favorito dos 6; este entra aguardando o julgamento
dele no screenshot.

Protótipo no simulador: núcleo `jq_zipper_*` em `custom/src/fidget.c`
— trilho vertical centrado, puxar pra baixo abre em V acima do
cursor (dentes intercalados abaixo), pra cima fecha; pegar no
cursor/puxador ou no trilho arrasta relativo sem teletransporte,
clamp nos extremos, tec por dente cruzado com contagem, soltar
mantém a posição (assentamento ≤ meio dente). Menu Fidgets com 8
atalhos (grade 3+3+2). Screenshot real: `custom/sim-fidget-ziper`
(meio aberto) e menu novo (+ `-redonda`). Overrides:
`JQ_SIM_PAGE=ziper`, `JQ_SIM_FIDGET=ziper`.

Limites honestos: som do tec ainda é evento do núcleo, toque provado
só no simulador, sem vibração. Push só com o Ti mandando.

### V3 / avaliar com a placa na mão

- **Areia/água (partículas)** — só faz sentido com giroscópio/
  acelerômetro confiável na placa; a 1.75 Standard tem IMU na ficha,
  mas ainda não comprovamos no nosso firmware. Sem IMU, vira arrastar
  com o dedo (bem menos mágico). Fica pra depois da placa chegar.
- **Pomodoro com o Juquinha** — não é fidget, é modo foco: 25 min,
  ele quietinho, comemora no fim. Branco/preto combina (tela quase
  apagada). Entra como modo, não como brinquedo.
- **Respiração guiada** — círculo branco que cresce/encolhe, ele
  respira junto. Simples e útil; pode entrar junto do pomodoro como
  "acalmar".
- **Mini-jogos** (memória, Simon, pescaria) — depois; jogo pede regra,
  placar e mais arte. Fidget é o contrário: sem objetivo.

Fora do plano: qualquer fidget que peça vibração (a placa não tem
motor — vibracall é ideia separada, via transistor, compra adiada) e
qualquer um que dependa de som alto (alto-falante é pequeno).

---

## 2. Design branco-sobre-preto AMOLED (regra geral)

Decisão do Ti: **branco e tela preta AMOLED**. Vale pra todos os
fidgets, sem exceção de cor:

- **Fundo preto puro (0,0,0)** — pixel AMOLED apagado, consumo mínimo,
  igual ao AOD. Nada de cenário colorido aqui: fidget é o modo
  "quase apagado" do gadget, pra usar no escuro, na mesa, sem chamar
  atenção.
- **Elementos em branco e tons de cinza** — linha branca (255) pro
  principal, cinzas (ex.: 160/96/48) pra profundidade, sombra e
  estado "gasto". Um único acento permitido se o Ti aprovar: o âmbar
  do relógio do AOD, só em detalhe mínimo (ex.: coraçãozinho). Padrão
  do plano: **sem acento**, branco puro.
- **Traço, não preenchimento** — contornos e linhas, áreas brancas
  grandes só em efeito curto (estouro da bolha, flash do spinner).
  Área branca grande e fixa = bateria e burn-in; linha fina = quase
  nada. Anti burn-in: elementos fixos deslocam poucos pixels com o
  tempo, reaproveitando `jq_aod_offset()` do núcleo.
- **Layout redondo 466×466** — área útil é o círculo inscrito; nada
  importante nos cantos (o AMOLED corta). Margem de segurança ~24 px
  da borda. Título pequeno no topo em fonte pixel branca, botão voltar
  (seta/contorno) no mesmo lugar das subpáginas atuais, relógio real
  pequeno e discreto (cinza) — fidget não pode esconder a hora.
- **Movimento suave e econômico** — alvo 20–30 fps só enquanto há
  movimento; parado, a tela congela (sem redesenho à toa). Animações
  curtas (estouro, careta) e física simples; nada de efeito pesado.
- **Som curto e opcional** — clique/estouro sintetizado baixinho,
  respeitando volume/mudo do sistema; nunca som contínuo. Se o som
  incomodar no teste, fidget funciona mudo sem perder nada.
- **Saída sempre óbvia** — voltar tocável, toque longo volta pra Home,
  wake word e botão físico interrompem o fidget na hora (assistente
  manda, brinquedo obedece). Timeout de inatividade (ex.: 2 min sem
  tocar) cai pro AOD, como o resto do gadget.

---

## 3. Fidget 1 — Bolha pra estourar

- **Layout**: grade hexagonal de bolhinhas em contorno branco dentro
  do círculo (anel externo menor pra caber na curva), cada bolha
  ~56–64 px de diâmetro — grande o bastante pro dedo sem mirar.
  Bolha "cheia": contorno branco + brilhinho (ponto cinza-claro).
  Bolha estourada: contorno cinza-escuro achatado por alguns segundos,
  depois "infla" de novo com animação curta. Sempre há bolha pra
  estourar; nunca acaba, nunca perde.
- **Gestos**: toque estoura a bolha sob o dedo (hit-test por distância
  ao centro); arrastar estoura em sequência, tipo passar o dedo na
  cartela — esse é o gesto principal, tem que ser gostoso. Toque
  rápido repetido na mesma bolha recém-estourada não faz nada (ela
  ainda tá inflando), sem punição.
- **Som**: "pop" curtíssimo sintetizado, altura variando levemente a
  cada estouro pra não virar metralhadora irritante; volume baixo,
  segue o mudo do sistema.
- **Reação do Juquinha**: ele não aparece na tela (fidget puro), mas a
  personalidade registra: sessão longa de bolha = afeto sobe um pouco
  e humor acalma (evento novo no núcleo, ex.: `JQ_EV_FIDGET`). Se
  estourar muito rápido por muito tempo, ele pode comentar depois, na
  Home — sarcástico, claro ("tá nervoso, sô?"). Sem interromper o
  fidget pra falar.
- **Contador**: opcional e discreto (cinza, canto inferior): total de
  bolhas da sessão. Sem recorde, sem meta — se o Ti achar que vira
  cobrança, sai. Decisão na aprovação da screenshot.

## 4. Fidget 2 — Apertar o Juquinha

- **Layout**: face do Juquinha grande, em **linha branca sobre preto**
  (contorno da cabeça, orelhas, focinho, olhos), ocupando o centro do
  círculo. É a mesma face do AOD, mas em traço e interativa. Bochechas
  são as zonas de aperto; olhos e boca animam por código (mesma
  lógica de expressões/visemas do núcleo).
- **Gestos**:
  - **Apertar e segurar** numa bochecha: a bochecha amassa (deforma o
    contorno), olho daquele lado fecha, ele faz careta. Soltou, volta
    com elasticidade (spring simples).
  - **Apertar forte/repetido**: careta vira puto — orelha pra trás,
    olho meio fechado, balãozinho branco com reclamação curta
    ("ô, sô!", "tá me apertando por quê?"). Personalidade manda:
    humor cai se exagerar, e ele lembra disso na próxima conversa.
  - **Carinho devagar** (arrastar leve na cabeça): olho fecha feliz,
    afeto sobe, pode soltar coraçãozinho branco subindo.
  - **Toque no focinho**: espirro/careta rápida, bobeira boa.
- **Som**: sem som por padrão, ou resmungo curtinho sintetizado só na
  reclamação — decidir no teste; voz falada aqui seria demais.
- **Reação/personalidade**: usa os eventos que já existem (carinho,
  bronca) com intensidade pelo gesto: carinho leve = `JQ_EV_PET`,
  aperto exagerado aproxima de bronca. O tom da próxima resposta da
  IA reflete isso via `jq_tone_hint()`. É o fidget que alimenta o
  "quase humano" que o Ti pediu.
- **Arte**: face em linha desenhada por código/asset vetorial simples
  (pontos de controle deformáveis), não sprite colorido — deformar
  sprite pixel art fica feio; linha deforma bonito e é baratíssima
  de desenhar. Frames de expressão viram poses dos mesmos pontos.

## 5. Fidgets seguintes (design resumido)

- **Spinner**: três braços em contorno branco, centro fixo; arrastar
  em círculo gira, soltar mantém girando com atrito até parar.
  Velocidade alta = rastro cinza (motion blur barato) e Juquinha
  tonto no centro (olho em espiral) se passar do limite.
- **Corda de violão**: seis cordas verticais (mi lá ré sol si mi,
  espessura decrescente), dedo cruzando a corda dispara a nota
  (síntese simples ou sample curto) e a vibração ondulante com eco
  cinza que amortece; arrastar atravessando todas = rasqueado.
  Juquinha do lado de olho fechado curtindo; toque repetido rápido
  demais na mesma corda pode render careta de "desafinou".
- **Catraca**: roda dentada em contorno branco, lingueta no topo
  que pula a cada dente com "tec" sintetizado curtinho; arrastar em
  círculo gira com inércia e atrito, velocidade alta vira zumbido
  de catraca de bicicleta. Juquinha no centro, olho em espiral se
  girar demais. Referência: reel que o Ti
  mandou em 25/12/2026.
- **Pomodoro/respiração**: círculo branco fino que enche/esvazia,
  face pequena em linha no centro respirando junto; fim do ciclo =
  comemoração curta. Tela quase toda preta o tempo todo.

---

## 6. Arquitetura (onde encaixa, sem código ainda)

Seguindo o padrão que já funciona no projeto — núcleo portátil
testável, renderer desenha, SDK só entrega entrada/saída:

- **Núcleo (`custom/`)**: módulo novo `fidget` (header + fonte) em C11
  puro, sem alocação dinâmica, mesmo estilo de `juquinha.c`/`weather.c`:
  estado de cada fidget (bolhas, deformação da bochecha, velocidade
  do spinner), passo de física por `dt_ms`, hit-test de toque,
  eventos pra personalidade. Roda igual no desktop e na placa, e é
  testável com gcc sem simulador.
- **Telas**: fidgets são subpáginas, não telas novas do ciclo
  principal — entram como página "Fidgets" (lista em branco/preto:
  Bolha, Apertar o Juquinha, depois Spinner/Violão/Catraca;
  desenhar na tela foi rejeitado pelo Ti em 25/12/2026, fora) aberta por um
  **atalho novo na Home** (vaga-lume em contorno branco, ícone de
  bolha/patinha), ao lado de Agenda/Luzes/Clima/lua. Voltar retorna
  pra Home; swipe continua reserva, como o Ti decidiu (atalho manda).
- **Renderer v3**: desenha os fidgets em branco/cinza sobre preto no
  mesmo caminho fullscreen; recebe toque do patch `JUQUINHA_V3_TAP`
  (precisa evoluir de "tap" pra toque com posição + arrastar +
  soltar — é o principal trabalho de entrada). Relógio real continua
  em overlay discreto.
- **Som**: pops/resmungos sintetizados curtos pelo caminho de som que
  o SDK já expõe; sem arquivo de áudio novo se der.
- **Personalidade**: um evento novo de fidget no núcleo (calma/afeto)
  e reuso de carinho/bronca no apertar; nada de sistema paralelo.
- **Simulador primeiro**: tudo nasce e é aprovado no simulador w175
  (mouse = dedo), screenshots reais 466×466 com máscara redonda,
  igual às fases anteriores. Placa só recebe depois de aprovado.

## 7. Fases de implementação (depois da aprovação deste plano)

1. **Entrada de toque completa** — posição/arrastar/soltar chegando ao
   renderer no simulador, com teste do gesto. (Pré-requisito dos dois
   fidgets; se travar aqui, o plano para e reporta.)
2. **Bolha pra estourar** — núcleo + desenho branco/preto + pop +
   screenshot de aprovação (grade cheia, meio estourada, arrastando).
3. **Apertar o Juquinha** — face em linha deformável, caretas,
   reclamação, carinho + screenshots (neutro, apertado, puto, feliz).
4. **Atalho na Home + página Fidgets** — vaga-lume novo, lista,
   voltar, timeout pro AOD, interrupção por wake word/botão.
5. **Testes + GitHub** — testes do módulo fidget (hit-test, física,
   limites), testes do núcleo rodando de novo, push só com o Ti
   mandando, como sempre.
6. **V2** — spinner, corda de violão e catraca, mesmo ciclo
   screenshot/aprovação. (Desenhar na tela: rejeitado pelo Ti,
   fora do plano.)

## 8. Testes e aprovação

- Testes unitários do módulo fidget com gcc (padrão do projeto):
  estourar bolha certa, reinflar no tempo, deformação volta ao zero,
  intensidade do aperto vira evento certo, nada sai do círculo.
- Screenshots reais do simulador 466×466 (com máscara redonda) de
  cada estado, pro Ti julgar sem dó — igual mockup→v2→v3.
- Critério de "gostoso": arrastar estourando em sequência sem falhar
  bolha, e apertar a bochecha com resposta imediata (<100 ms
  percebido). Se o toque do simulador/placa não entregar isso, a
  gente sabe na fase 1, antes de investir no resto.

## 9. Riscos e limites (honestidade)

- **Touch é o risco nº 1**: hoje o renderer recebe tap; fidget pede
  posição contínua e arrastar. No simulador é mouse (fácil); na placa
  é o controlador touch da 1.75 — taxa de leitura e precisão ainda
  não comprovadas no nosso firmware. Bolha grande e hit-test generoso
  mitigam; apertar pede o mesmo cuidado.
- **Giroscópio/IMU incerto**: areia/água
  dependem de confirmar o IMU no firmware real. Por isso ficaram fora
  da v1; nenhum fidget da v1 depende dele.
- **Som pequeno**: alto-falante da placa é modesto; pop tem que ser
  curto e não estridente, e tudo funciona mudo. Vibração não existe
  na placa (sem motor) — feedback é visual + som opcional.
- **Burn-in/bateria**: branco sobre preto é econômico, mas elemento
  branco fixo por horas marca AMOLED. Mitigação já no plano: traço
  fino, deslocamento anti burn-in, timeout pro AOD.
- **Não virar joguinho**: sem placar, recorde ou meta por padrão.
  Se começar a cobrar desempenho, deixou de ser fidget anti-celular.
- **Conteúdo só quando pronto** (decisão do Ti): nada de vídeo do
  processo; fidget aparece quando estiver redondo na Pokébola.

---

## Resumo pra aprovação do Ti

V1 com **bolha pra estourar + apertar o Juquinha**, tudo **branco em
linha sobre preto AMOLED** (economia de bateria, estilo AOD), atalho
novo na Home, toque/arrastar como pré-requisito, personalidade
reagindo (carinho amolece, aperto demais deixa puto), screenshots
reais pra aprovar antes de qualquer push. Spinner, corda de
violão e catraca na v2 (desenhar na tela rejeitado pelo Ti);
areia/água só com a placa na mão pra confirmar o giroscópio.


## Ajuste 25/12 noite (Ti): tela limpa + swipe voltar

Dentro de cada fidget sem hora, sem título e sem seta — só a animação
centralizada dentro do aro da tela. Voltar é swipe da esquerda pra
direita (da borda, pra não brigar com o arrastar de cada fidget), em
todos os fidgets, no menu e nas subpáginas. Implementado e testado;
aguardando aprovação junto do labirinto pra subir pro GitHub.

## Ajuste 27/12/2026 (Ti): bolinha pegada e arremessada

Além de inclinar/chacoalhar o aparelho (acelerômetro na placa,
arrastar longe no simulador), tocar na bolinha pega ela com o dedo:
arrastar move dentro da arena e soltar arremessa com a velocidade
do gesto, rebatendo nas bordas com inércia até perder energia.
Segurar parado antes de soltar mata o embalo. Implementado e
testado no simulador em 27/12/2026; detalhe no `custom/README.md`.
