# Mockup — cena Brincar

**Status:** proposta para aprovação. Nenhum código de firmware foi alterado.
**Base:** `main` em `09967e0` (já com a Saúde). As 18 suítes passam nessa base.
**Ativos reais:** fundos `jq_bg_home_dia`, `jq_bg_home_noite` e `jq_bg_luzes`, sprite `jq_dog_neutro`, rosto de `jq_face.h` e fonte do renderizador. As telas são um render fora do simulador, não uma captura. Os tons de tarde, frio e calor são aproximados; na cena entram o céu vivo, as folhas e a fumaça da Home.

## Prancha geral

![prancha](prancha_geral_brincar.png)

## A corrida atrás da bola

![corrida](destaque_corrida.png)

## Telas 466×466

| Tela | Estado | O que acontece |
|---|---|---|
| [01](01_esperando.png) | Esperando a bola | Quica no lugar olhando a bola. 3 cartas: bola, corda e fruta. |
| [02](02_lancando.png) | Peteleco | O dedo empurra a bola para cima. |
| [03](03_correndo.png) | Correndo atrás | De costas, encolhendo, com poeira. |
| [04](04_pegou.png) | Pegou | Vira de frente, lá longe, com a bola na boca. |
| [05](05_voltando.png) | Voltando | Cresce e quica, cabeça balançando. |
| [06](06_entregou.png) | Entregou | Pulo, corações, +2 carinho e −2 energia. |
| [07](07_cabo_puxando.png) | Cabo de guerra | Segura e puxa; 3 estrelas enchem. |
| [08](08_cabo_fim.png) | Soltou | A corda escapa, ele quase cai e ri. |
| [09](09_fruta.png) | Pega a Jabuticaba | Ele anda para baixo da fruta. |
| [10](10_fruta_nhac.png) | Nhac | A fruta tocada voa até ele. |
| [11](11_fruta_fim.png) | Fim da partida | Placar. |
| [12](12_fim_feliz.png) | Fim feliz | Festa na 10ª jogada. |
| [13](13_cansado.png) | Cansado | Deita, língua de fora e depois cochila. |
| [14](14_recusa_energia.png) | Recusa | Energia abaixo de 20: a cena já abre com ele deitado. |
| [15](15_voltou.png) | Saiu e voltou | A jogada continua de onde parou. |
| [16](16_chuva_esperando.png) | Chuva | Dentro de casa, com bola de meia. |
| [17](17_chuva_escorregao.png) | Escorregão | Na volta ele patina no tapete. |
| [18](18_tarde.png) · [19](19_noite.png) · [20](20_frio.png) · [21](21_calor.png) | Hora e clima | Entardecer, noite, frio e calor. |

## Gestos

Pensados para 4 anos: não dá para errar.

| Gesto | Como | Se "errar" | Animação |
|---|---|---|---|
| Bola | Arrastar ou dar peteleco na bola. Um toque simples também lança. | Lance fraco vai mais perto, e ele busca igual. | [bola](anim_bola.gif) |
| Cabo de guerra | Segurar o punho e puxar. 3 s de puxada somados enchem as estrelas. | Soltar não perde o que já puxou. | [cabo](anim_cabo.gif) |
| Jabuticaba | Tocar na fruta, como hoje. | Fruta que cai só passa para a próxima. | [fruta](anim_fruta.gif) |
| Cansaço | Automático. | — | [cansado](anim_cansado.gif) |
| Chuva | Mesmos gestos. | — | [chuva](anim_chuva.gif) |

Durante uma jogada as cartas somem e só fica o voltar. O título é uma pílula curta no topo.

## Regras propostas

| Regra | Proposta |
|---|---|
| O que é uma jogada | 1 bola entregue ou 1 cabo de guerra completo. Uma partida de jabuticaba (8 frutas) vale 3 jogadas. |
| Por jogada | carinho +2, energia −2, humor +4 |
| Brincar demais | Na 10ª jogada seguida ele faz festa e deita. Zera dormindo ou após 30 min sem brincar. |
| Energia baixa | Abaixo de 20 (`jq_dormir_too_tired`) a cena abre com ele deitado. Sem custo e sem punição. |
| Chuva | Quando o cenário está em chuva (`ENV_CHUVA`). Se o tempo mudar no meio, troca só depois da jogada. |
| Noite | Ele fica acordado na cena, mesmo com a Home mostrando sono. |
| Anti-farm | Paga só quando a jogada termina. Sair e voltar mantém a etapa, o contador e a partida, sem pagar de novo. |

A sessão fica na RAM, como nas outras cenas: reiniciar o aparelho zera o contador de 10, mas a energia gasta continua salva. **O save não muda.**

## O corpo novo sem sprite novo

O sprite não tem rosto desenhado: olhos e boca são colocados por código. Isso permite usar o mesmo desenho para tudo.

| Pose | Como é feita |
|---|---|
| Correndo para longe | Não desenha o rosto, troca o creme pela cor do pelo e esconde a medalha: vira as costas. Encolhe conforme se afasta. |
| Voltando | Frente normal crescendo, bola desenhada na boca. |
| Galope | Pulo, estica e achata, patas alternando por faixa de linhas. |
| Deitado | A cabeça desce, o corpo é achatado na vertical e alargado, o rabo se recolhe e as patas são desenhadas por código. |
| Cabo de guerra | O deslocamento por linha da cabeça torta do Estudar, mais achatar no puxão. |

Limite: ele corre em profundidade (para longe e de volta), nunca de lado. Corrida de perfil exigiria sprite novo, de cerca de 19,6 KB por pose.

### Custo por frame

Medido no computador (x86, `-O2`), só fundo e cachorro, grade 233×233:

| Caso | ms por frame (2 rodadas) |
|---|---|
| Só o fundo | 0,08 a 0,15 |
| Parado | 0,21 a 0,22 |
| Correndo de frente | 0,21 a 0,22 |
| Correndo de costas | 0,20 |
| Deitado | 0,21 |
| Puxando | 0,21 a 0,22 |

As poses custam praticamente o mesmo que ele parado. **Esses números não são do ESP32-S3** e servem só para comparar; o tempo real precisa ser medido na placa, com orçamento de 80 ms por frame (12,5 fps). Na implementação vale calcular a linha de origem uma vez por linha, e não por pixel.

## Pontos de atenção nos testes

| Onde | O que há hoje | Proposta |
|---|---|---|
| `test_games.c` (jabuticaba) | toque na fruta e fim das 8 | Sem mudança: `jq_catch_*` fica igual. |
| Núcleo, `JQ_EV_PLAY` | carinho +8, energia −6, humor +12 no fim da partida | Evento fica. A cena passa a usar um novo, `JQ_EV_PLAY_TURN`, no fim do enum. Nenhum teste atual usa `JQ_EV_PLAY`. |
| `jq_dormir_too_tired` | usado pelo botão Brincar | Sem mudança na função. |
| Novo `test_brincar.c` (19ª) | — | Etapas, pagamento único, 10 jogadas, zerar, reentrada e energia baixa. |

Mudanças de comportamento, mesmo sem teste quebrar:

1. **Recusa:** hoje o botão Brincar do Cuidar mostra `SEM BRINCAR`. Passa a abrir a cena com ele deitado, como o Estudar.
2. **Partida de jabuticaba:** hoje paga carinho +8; passa a +6. A energia continua em −6.
3. **Reentrada:** hoje abrir o Brincar reinicia a partida; passa a continuar.

Na implementação, o texto do Brincar no `custom/README.md` também muda.
