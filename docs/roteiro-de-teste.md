# Roteiro de teste na placa (1.75)

Um item por vez. Anote passou / falhou e guarde o log do que falhar.

| # | Faça | Esperado |
|---|------|----------|
| 0 | Antes de tudo: `esptool.py --chip esp32s3 read_flash 0 0x1000000 fabrica.bin` | Arquivo de 16 MB guardado |
| 1 | Compilar e gravar | Sobe na Home, sem reiniciar sozinho |
| 2 | Parear no app Muse | Conecta, hora certa |
| 3 | Segurar BOOT, perguntar algo curto, soltar | Escuta, pensa, resposta no balão |
| 4 | Pedir uma resposta longa | Balão vira as páginas até o fim |
| 5 | Tocar na tela no meio da resposta | Cala, volta pra Home, nada novo é enviado |
| 6 | Logo depois do 5, fazer outra pergunta | Funciona normal |
| 7 | Pergunta que demore | Cartaz de atividade com cronômetro |
| 8 | Pergunta com data ou número | Popup de dado |
| 9 | Na bateria, deixar parado | Descansa e apaga; toque ou BOOT acorda |
| 10 | Cuidar: comer, banho, brincar, estudar | Animação e barrinha sobem |
| 11 | Desligar e ligar | Barrinhas voltam |
| 12 | Cada fidget | Toque responde, volta funciona, tem som |
| 13 | Motor no GPIO16 (se montado) | Vibra nos fidgets |
| 14 | Uma carga inteira de uso | Anotar quanto durou |

## Movimento (Bolinha e Labirinto)

1. Em pé, a bolinha desce. Se subir, inverta `JQ_IMU_SIGN_Y` em `jq_imu.h`.
2. Abaixe o lado direito: ela vai pra direita. Se for pra esquerda, inverta `JQ_IMU_SIGN_X`.
3. Se ela andar "de lado", ligue `JQ_IMU_SWAP_XY`.
4. Deitado na mesa, ela não sai correndo sozinha.
5. Chacoalhe de leve: ela quica.

## Comer interativo (30/12/2026)

Só prova na placa pareada; no simulador o gesto é com o mouse.

1. Arrastar um prato até a boca a 12,5 fps: a comida acompanha o
   dedo sem rastro nem salto, os olhos seguem e o alvo dourado
   aparece na boca. Se parecer travado, anotar (é o risco conhecido
   do teto de redesenho animado).
2. Soltar longe da boca: a comida volta ao prato, sem bocada.
   Toque rápido no prato: ele balança, sem bocada.
3. Soltar na boca: cabeça abaixa, entalhe na comida, migalhas,
   balão NHAC!, som de nhac e vibração leve (~45 ms no GPIO16).
   Barra de saciedade sobe um degrau (+11) por bocada, sem número.
4. Com a barra passando do risco branco (acima de 90): ele vira a
   cara, patinha barra com X vermelho e balão CHEIO!. Insistir de
   novo: dor de barriga (cara esverdeada, olhos ><, vinheta
   vermelha, vibração ~100 ms) e a saúde cai 10 na tela Cuidar.
5. Fechar as 4 bocadas, sair e reentrar: entra satisfeito
   (BARRIGUINHA CHEIA, pratos esmaecidos), sem pagar de novo.
   Só volta a comer quando a saciedade cair 20 pontos do nível em
   que a refeição fechou (anti-farm pela fome, sem relógio).
   Conferir também: comer 2 bocadas, sair e reentrar retoma nas
   2 bocadinhas douradas, não zera.
6. Prato favorito do dia com aro dourado e estrelinha; de manhã
   (5h–10h) cozinha dourada com canequinha, à noite (18h–23h)
   paleta noturna com lua na janela. Puto: faz charme (HMPH..)
   na primeira oferta e cede na segunda (favorito cede de cara).
7. Os 3 pratos mudam a cada entrada, sem repetir a mesma
   sequência, e as 6 comidas aparecem no rodízio.

## Dormir interativo (31/12/2026)

Só prova na placa pareada; no simulador o gesto é com o mouse.

1. Cuidar > DORMIR: entra acordado na cama, abajur aceso, dica
   PUXA A CORDINHA. Tocar/puxar a cordinha (bolinha dourada ao
   lado do abajur) apaga a luz e a cordinha balança; puxar de novo
   reacende. Conferir se o dedo acerta a cordinha sem esforço
   (hitbox r=18 na grade lógica) e se não confunde com a cama.
2. Arrastar o cobertor pra cima a 12,5 fps: acompanha o dedo sem
   rastro, linha tracejada marca a metade; soltar antes devolve,
   toque rápido só balança. Coberto + escuro = dormindo (Zzz,
   depois balão de sonho osso/bola/jabuticaba sem repetir seguido).
   Cobrir com a luz acesa não dorme; apagar depois dorme.
3. Dormindo, tocar no Juquinha 1 vez: resmunga HMM.. com bolinha
   1/3 e segue dormindo (vibração leve). 2ª: PARA.. 2/3. Esperar
   ~8 s sem tocar: bolinhas somem devagar e ele volta ao Zzz/sonho.
   Sair pelo voltar no 2/3 e reentrar: continua 2/3, coberto e no
   escuro (anti-farm, sem bônus de entrada).
4. 3º toque seguido: acorda puto (EI! DORMIR!, vinheta vermelha,
   luz volta, cobertor bagunçado, vibração forte). Com energia
   abaixo da metade (risco branco na barra), selo -10 HUMOR e o
   humor cai na tela Cuidar; acima, sem selo. Toque seguinte volta.
5. Energia na barra sobe +2 a cada 2 min dormindo (conferir em
   ~5 min: +4 ou +6). Descobrir ou reacender a luz acorda de
   leve, sem penalidade.
6. Com energia bem baixa (barra vermelha, < 20): boceja na cama e
   na tela Cuidar; Estudar abre com cochilo no caderno e Brincar
   abre deitado (desde 01/01/2027, sem SEM BRINCAR), sem custo.

## Banho interativo (31/12/2026)

Só prova na placa pareada; no simulador o gesto é com o mouse.

1. Cuidar > BANHO sujo: manchinhas, cheirinho, água turva e
   patinho boiando; escovinha destacada com aro dourado à direita
   da banheira, chuveirinho e toalha esmaecidos. Pegar a
   ferramenta errada só balança, sem avançar. Arrastar a escova
   sobre ele a 12,5 fps: espuma nasce onde passa (até 3 níveis),
   bolhas sobem e a barra de limpeza sobe aos poucos, sem salto.
   Se parecer travado ou a escova difícil de pegar, anotar.
2. Esfregou bastante: etapa vira 2/3, chuveirinho da parede
   destaca. Arrastar o chuveirinho sobre ele: mangueira acompanha,
   jatos derretem a espuma onde passam. Soltar: ele volta pro
   suporte. Só avança quando a espuma some toda.
3. Etapa 3/3: toalha do varal destaca; arrastar sobre ele seca as
   gotinhas (varal fica vazio enquanto arrasta). Secou: sacudida
   com gotinhas voando, selo CHEIROSO e brilhos; toque volta.
4. Sair pelo voltar no meio (com espuma) e reentrar: continua na
   mesma etapa, com a mesma espuma, sem pagar limpeza de novo.
   Concluir, sair e reentrar: entra cheiroso; só toma outro banho
   quando a limpeza cair 20 pontos do fechamento (anti-farm).
5. Já limpo (barra passando do risco branco, acima de 90): pegar
   a escova faz ele fugir da espuma (SAI ESPUMA!). Insistir:
   DE NOVO?, patinha barrando com X, vinheta vermelha, vibração
   forte e selo -5 HUMOR; a limpeza não muda. Uma vez por entrada.
6. Sujo demais (barra vermelha, abaixo de 25): SUJO DEMAIS, cara
   abatida e selo -2 SAUDE / 2 MIN; conferir em ~5 min se a saúde
   cai 4 ou 6 na tela Cuidar (regra que já existia).
7. Dia quente (acima de 28 °C no clima): água azul-gelo, sol
   forte na janela e DELICIA! no enxágue. Sem dado de clima,
   água normal, sem inventar temperatura.

## Estudar interativo (31/12/2026)

Só prova na placa pareada; no simulador o gesto é com o mouse.

1. Cuidar > ESTUDAR: sala de aula com lousa, mesinha e caderno;
   3 cartas embaixo. Tocar na certa: anel no dedo, carta verde,
   resposta voa até a lousa, orelhas em pé, pulinhos, +4 e
   corações; pontinho de progresso acende. Conferir se o voo a
   12,5 fps parece suave e se a carta acerta sem esforço.
2. Tocar na errada: carta treme e apaga (sem X), cabeça entorta,
   DE NOVO!, mesma pergunta e nenhuma barrinha cai. Acertar
   depois do erro paga +4 igual (decisão do Ti).
3. Fechar as 5: nota sobe de 5 até a nota, estrelas acendem uma
   a uma com pulinho, PARABENS!/MUITO BEM!/APRENDI! conforme a
   nota; toque volta. Sair e reentrar: mesma nota, sem pagar de
   novo; só libera lição nova quando o saber cair 4 pontos
   (~8 min) e a matéria muda (rodízio contas/cores/figura/ABC).
4. Sair no meio (com uma carta apagada) e reentrar: mesma
   pergunta, mesmo progresso, carta continua apagada.
5. Energia bem baixa (< 20): ESTUDAR abre a cena e ele cochila
   no caderno (SONINHO.., Z subindo, HORA DE DORMIR), sem
   cartas; progresso guardado. BRINCAR continua recusando na
   tela Cuidar. Cair abaixo de 20 no meio da lição não expulsa.
6. Três lições sem descanso: a quarta recusa com CABECA CHEIA,
   rabisco girando e gota escorrendo. Esperar 30 min ou dormir:
   libera de novo.
7. Energia cai 8 uma vez por lição (no 1º acerto); saber sobe
   +4 por acerto, no máximo +20 por lição (conferir nas
   barrinhas da tela Cuidar).

## Saúde e vacina interativa (31/12/2026)

Só prova na placa pareada; no simulador o gesto é com o mouse.

1. Cuidar > SAUDE: consultório com quadro da vacina (data que
   tomou e validade), balança e 3 cartas (termômetro, colher,
   carimbo). Entrar e sair sem fazer nada: nenhuma barrinha
   sobe (o +40 por entrada acabou).
2. Arrastar o termômetro até a boca: coluna sobe em ~2 s e sai
   o selo. Dodói de resfriado/barriga: FEBRE 38.9 laranja e a
   colher acende. Pulga/saudável: SEM FEBRE verde, sem prêmio.
   Toque rápido na carta só balança; soltar longe devolve.
3. Dodói (cachecol/gotinha, pulguinhas ou redemoinho): arrastar
   a colher até a boca, GLUP! com cartas travadas ~1 s, sintoma
   some, pulinhos, corações e +40 de saúde na tela Cuidar.
4. Saudável e saúde alta: colher vira a cara (NAO PRECISO!) sem
   custo na 1ª vez do dia; insistir dá HUNF!, −5 de humor uma
   vez e a colher apaga até o dia seguinte. Saúde abaixo de 60
   aceita o remédio mesmo sem doença.
5. Vacina vencida (quadro laranja com "!"): arrastar o carimbo
   até o corpo, ele treme de medinho olhando; soltando, PIC! de
   olho fechado com estrelinhas e curativo, sem agulha nenhuma.
   Depois, carinho com o dedo se movendo sobre ele enche 3
   corações (parar não apaga); sair e voltar retoma o consolo.
   Completando: medalha de coragem e carinho/humor sobem uma
   vez só. Em dia: carimbo apagado, tocar mostra VACINA EM DIA.
6. Doença tira −1 de saúde a cada 30 min e para no piso 30:
   deixar dodói um dia e conferir que nunca passa disso nem
   existe fim de jogo. Desligar e religar: doença, vacina,
   consolo e recusa do dia continuam (chave juquinha/saude na
   NVS); voltar de dias fora sorteia no máximo 1 vez e cobra no
   máximo 1 dia de dano.
7. Sem relógio sincronizado: vacina não vence nem sorteia
   doença; ao sincronizar, a data da vacina tomada sem hora é
   carimbada e o quadro passa a mostrar as datas certas.

## Brincar interativo (01/01/2027)

Só prova na placa pareada; no simulador o gesto é com o mouse.

1. Cuidar > BRINCAR: pomar vivo com 3 cartas (bola, corda,
   fruta) e ele quicando esperando. Entrar e sair sem jogar:
   nenhuma barrinha mexe.
2. Arrastar a bola e soltar (peteleco) ou só tocar nela: ele
   corre de costas encolhendo com poeira, pega lá longe, volta
   crescendo com a bola na boca e entrega com pulo e corações;
   carinho +2 e energia −2 uma vez só, no fim. Lance fraco vai
   mais perto e ele busca igual. Sair no meio da corrida e
   voltar: a mesma jogada continua, sem pagar de novo.
3. Carta da corda: segurar o punho azul e puxar; 3 s somados
   enchem 3 estrelas (soltar no meio não perde o puxado), a
   cabeça sacode e o corpo achata; no fim a corda escapa, ele
   quase cai rindo e paga +2/−2 uma vez.
4. Carta da fruta: Pega a Jabuticaba com ele andando embaixo da
   fruta; tocar na fruta faz ela voar pra boca dele (nhac).
   Fim das 8: placar e +6 de carinho / −6 de energia uma vez.
   Sair no meio e voltar retoma a mesma partida.
5. Jogar 10 jogadas seguidas (bola/cabo = 1, partida = 3): na
   10ª faz festa com confete e deita cansado de língua de fora;
   reabrir não libera. Dormir ou esperar 30 min sem brincar
   zera o contador e ele levanta.
6. Energia < 20: Brincar abre com ele deitado (AGORA NAO...),
   sem custo nem punição; descansar e voltar, ele levanta.
7. Com chuva: a cena é dentro de casa, bola de meia e tapete;
   na volta ele escorrega no tapete. Chuva começando no meio da
   jogada só troca o cenário depois que ela termina. À noite
   ele brinca acordado no pomar; no frio sai fumacinha e no
   calor ele espera de língua de fora.

## Menu Cuidar: anéis, nomes e sons (01/01/2027)

Só prova na placa pareada; no simulador o gesto é com o mouse.

1. Cuidar: 6 bolinhas em volta dele com nome em pílula escura
   legível (os de baixo puxados pro centro, sem corte da borda)
   e anel de estado: Comer=saciedade, Banho=higiene,
   Brincar=carinho, Estudar=saber, Saúde=saúde, Dormir=energia.
   Anel enche na proporção do valor; vermelho abaixo de 30,
   amarelo de 30 a 59, verde de 60 pra cima. Ícone do Estudar
   é um lápis. Toque nas bolinhas de baixo acerta sem esforço.
2. Dormindo: só o Dormir fica aceso e vira ACORDAR; os outros
   ficam apagados sem nome e tocar neles faz "hum-hum" baixo
   sem acordar. ACORDAR acorda normal.
3. Sons por código, sem arquivo embarcado: toque macio nos
   botões do Cuidar, "au au" no carinho, "hum-hum" na recusa,
   bocejo ao abrir o Cuidar cansado (energia < 20). No cuidado,
   clique e buzz dos fidgets viram sons macios. Dois sons
   seguidos entram na fila (acerto + vitória do Estudar tocam
   os dois). Configs > Sons desligado cala o Cuidar também.
4. Fidgets só soam e vibram com um deles na tela: deixar
   Newton/bolinha rodando e sair pra Home/Cuidar não pode
   vazar som nem vibração em segundo plano.
5. Carente no Cuidar: carinha de dodói sem choro; fora do
   Cuidar, o choro continua como era.

## Ele pedindo as coisas (02/01/2027)

Só prova na placa pareada; no simulador o gesto é com o mouse.

1. Home com uma necessidade abaixo de 60: balãozinho de pensamento
   com a bolinha do Cuidar (fome, sono, sujeira, carinho, dodói,
   bola), carinha combinando e som baixinho uma vez. Tocar no balão
   abre a cena certa; carinho faz ali mesmo (+12) e a bola só volta
   a ser pedida 10 min depois. Com pedido na tela, a Lua some (e o
   toque dela também); o tempo de tela continua valendo.
2. Ignorar: balão some em 60 s, sem choro nem punição, e lembra
   mudo a cada 30 min. Dois pedidos seguidos não soam a menos de
   10 min um do outro. Das 22h às 6h o balão vem sem som; dormindo
   não pede; fora da Home não acende a tela, aparece na volta.
3. Urgência: menor valor manda; empate dodói > fome > sono >
   sujeira > carinho > tédio; o pedido atual só troca por outro
   10 pontos abaixo. Não pede comida com refeição fechada, banho
   já pago, nem bola cansado (energia < 20) ou depois das 10
   jogadas. Doente com saúde alta pede remédio; saúde abaixo de 60
   sem doença também pede, e a cena mostra TUDO BEM! aceitando a
   colher.
4. Chuva e noite: balão e carinha legíveis. No frio/calor, pedindo
   carinho ele não chega perto (bafo/língua no lugar). Precisando
   de cuidado, carinha abatida sem choro na Home e na tela apagada;
   bronca continua chorando como antes.
5. Configs > Sons desligado cala os pedidos também. Reiniciar pode
   soar um pedido uma vez de novo (tempos em RAM, save intacto).
