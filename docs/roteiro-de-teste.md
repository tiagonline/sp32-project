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
