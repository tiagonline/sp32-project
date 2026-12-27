# Onde liga o sensor e o vibracall — guia pra leigo

Placa: **Waveshare ESP32-S3 1.75 Standard** (a da Pokébola).
Atrás da placa tem uma fileira de 8 pinos chamada **header H2**. É ali que
liga tudo, sem mexer no resto da placa.

![Diagrama de ligação](ligacao-sensor-vibracall.png)

## A ideia em uma frase

O sensor usa 4 fios, o vibracall usa 1 fio de comando (mais energia e
terra emprestados). Os pinos GPIO16, 17 e 18 são os únicos livres da
placa — e eles fecham exato: 17 e 18 pro sensor, 16 pro vibracall.

## Tabela de ligação

| Fio (cor sugerida) | Sai da placa (H2) | Vai para |
|---|---|---|
| 🔴 vermelho | pino 3 — **3V3** | **VCC** do sensor |
| ⚫ preto | pino 2 — **GND** | **GND** do sensor |
| 🟡 amarelo | pino 6 — **GPIO17** | **Trig** do sensor |
| 🟢 verde | pino 7 — **GPIO18** | **Echo** do sensor |
| 🟣 roxo | pino 8 — **GPIO16** | resistor → transistor → vibracall |

Pinos que **não** usa: pino 1 **VBUS** (proibido, ver avisos) e pinos 4/5
(GPIO44/43, ficam livres pra debug).

As cores são só sugestão pra não confundir — o que manda é o **nome**
impresso na placa e no sensor. Se o fio que você tem é de outra cor, tudo
bem: etiqueta com fita e caneta nas duas pontas.

## Peças

Já compradas (pedido de 25/12/2026): sensor HC-SR04 versão 3.3–5V,
vibracall 1027, conectores MX1.25.

⚠️ **Faltam 3 pecinhas baratas pro vibracall** (não estavam no carrinho):

1. **Transistor NPN** — 2N2222 ou BC337 (é o "interruptor" que liga o
   motor; o pino da placa é fraquinho demais pra ligar o motor direto)
2. **Resistor de 1 kΩ** — marrom-preto-vermelho (protege o pino da placa)
3. **Diodo 1N4148** — o de vidrinho com uma faixa numa ponta (absorve o
   "coice" elétrico do motor quando ele desliga)

Qualquer loja de eletrônica tem os três por centavos, ou entram num
próximo pedido do AliExpress.

## Passo a passo

1. **Desligue tudo.** Tire o USB e desconecte a bateria antes de soldar
   qualquer fio. Soldar com a placa ligada pode queimar a placa.
2. **Ache o header H2** atrás da placa e confira os nomes impressos ao
   lado dos pinos. Se a ordem na sua placa for diferente do desenho,
   vale o que está impresso nela — me manda uma foto que eu confiro
   com você antes de soldar.
3. **Confira o sensor.** Ele precisa ser a versão **3.3–5V** (a que foi
   comprada). Olhe o chip dele: se estiver escrito RCWL-9610 ou
   HC-SR04P, é a versão certa. Se for a versão só-5V, **não ligue o fio
   Echo** — me avisa antes.
4. **Solde os 4 fios do sensor** seguindo a tabela: vermelho no 3V3,
   preto no GND, amarelo no GPIO17, verde no GPIO18. O header é de
   pinos grandes (2,54 mm), solda fácil. Pode soldar fio direto no pino
   ou uma barrinha de pinos pra encaixar e tirar depois.
5. **Monte o vibracall** (quando tiver as 3 pecinhas):
   - fio roxo do **GPIO16** → **resistor de 1 kΩ** → perna **B** (base)
     do transistor;
   - perna **C** (coletor) do transistor → fio **negativo (−)** do
     vibracall;
   - fio **positivo (+)** do vibracall → **3V3** (emenda no mesmo fio
     vermelho do sensor);
   - perna **E** (emissor) do transistor → **GND** (emenda no fio preto);
   - **diodo** atravessado nos dois fios do vibracall, com a **faixa
     virada pro lado do +** (pro 3V3).
   - ⚠️ As pernas B, C e E mudam de posição conforme o modelo do
     transistor. Não confie só no desenho: quando a peça chegar, me
     manda foto dela que eu te digo qual perna é qual antes de soldar.
6. **Confira antes de ligar.** Olhe se nenhum fio encosta no vizinho
   (solda vazada juntando dois pinos é o erro mais comum). Se quiser,
   me manda uma foto da ligação que eu reviso antes de você energizar.
7. **Ligue e teste.** Primeiro só no USB, sem bateria. O sensor fica na
   **base da Pokébola**, olhinhos pra frente (ele não cabe dentro da
   esfera). Aí a gente calibra as distâncias: mão perto = susto,
   você sentado = presente, saiu da frente = volto a dormir.

## Avisos de segurança (os que importam)

- 🚫 **NUNCA ligue o sensor no pino VBUS.** Ele é 5V: o fio Echo
  devolveria 5V pra dentro da placa e pode fritar o ESP32, que só
  aguenta 3,3V. Energia do sensor é sempre no **3V3** (pino 3).
- 🔌 **Desligue USB e bateria antes de soldar.** Sem exceção.
- 🔋 **Polaridade da bateria é outro capítulo:** antes de plugar a
  bateria na placa, conferir conector MX1.25 e qual fio é + e qual é −
  (vermelho +, preto −). Invertida, queima na hora.
- 🧲 **Vibracall nunca direto no GPIO.** Sempre via transistor +
  resistor + diodo, como no desenho. Direto, ele puxa corrente demais
  do pino e o coice ao desligar pode danificar a placa.
- 👀 **Na dúvida, foto antes de ligar.** Uma foto da ligação me deixa
  conferir tudo sem risco nenhum.
