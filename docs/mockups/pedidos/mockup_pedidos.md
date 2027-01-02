# Mockup — ele pedindo as coisas

**Status:** aprovado em 01/01/2027 e implementado na branch `feature/pedidos` (falta conferir na placa). Nenhum código do firmware foi alterado no repositório.
**Base:** `main` em `cc62e6f`. As 20 suítes passam nessa base.

## Como as imagens foram feitas

| O quê | Origem |
|---|---|
| Home (pomar, céu, noite, chuva, relógio, bateria) | **Simulador**, código atual |
| Cachorro, rostos, botões e ícones das bolinhas, cenas Comer e Dormindo | **Simulador**, ativos reais |
| Balão, tigela, bola, mosquinhas, patinhas, gota, Z, ronco e expressões forçadas | **Patch descartável de mockup** numa cópia do SDK. Não está no repositório e não é o código final. |
| Prancha, destaque e montagem do GIF | **Fora do simulador** (Python) |
| `sons_pedidos.wav` | **Fora do simulador**: prévia das notas da tabela, não é o sintetizador do firmware |

## Prancha geral

![prancha](prancha_geral_pedidos.png)

## O balãozinho

![balão](destaque_balao.png)

Nuvem branca com contorno escuro, duas bolinhas de pensamento até a cabeça e, dentro, a **mesma bolinha do Cuidar** (mesma cor e ícone). A criança liga o pedido ao botão sem ler.

[GIF: o pedido aparece e o toque abre o Comer](anim_pedido_e_toque.gif)

## Pedidos

| Pedido | Valor (`needs`) | Quando | Gesto dele | Toque no balão abre |
|---|---|---|---|---|
| [Fome](01_fome.png) | `satiety` | < 60 | olha para você e para a tigela, barriga ronca | Comer |
| [Sono](02_sono.png) | `energy` | < 60 | bocejo, olho fechando, Z | Dormir |
| [Sujeira](03_sujeira.png) | `hygiene` | < 60 | coça a cabeça, mosquinhas | Banho |
| [Carinho](04_carinho.png) | `affection` | < 30 | chega perto e encosta as patinhas | carinho na própria Home |
| [Dodói](05_dodoi.png) | `health` ou doença | < 60 ou doente | carinha abatida | Saúde |
| [Tédio](06_tedio.png) | `affection` | 30 a 59 | traz a bola | Brincar |

Duas coisas que o pedido original não previa:

- **Não existe valor de tédio no jogo.** Em vez de criar um e mexer no save, carinho e tédio dividem o `affection`: amarelo vira bola, vermelho vira coração.
- **Carinho não tem cena no Cuidar.** O toque no balão faz o carinho ali mesmo (`JQ_EV_PET`, o mesmo de tocar nele hoje: +12).

**Estudar não gera pedido**, porque não está na lista.

Outras telas: [noite](07_noite_fome.png), [chuva](08_chuva_tedio.png), [dodói na chuva](09_chuva_dodoi.png), [sono à noite](10_noite_sono.png), [aparecendo](11_aparecendo.png), [toque](12_toque.png), [cena aberta](13_cena_aberta.png), [ignorado](14_ignorado.png), [dormindo](15_dormindo.png).

## Urgência e desempate

1. Só entra quem está **abaixo de 60**. Doença com saúde em 60 ou mais conta como 59.
2. **Não pede o que a cena recusaria** (ele passa para o próximo):
   - Comer: refeição fechada e a fome ainda não caiu 20 (`jq_comer_meal_blocked`). Isso acontece com a fome ainda abaixo de 60.
   - Banho: `jq_banho_session_blocked`.
   - Brincar: energia abaixo de 20 ou já fez as 10 jogadas.
3. Vence o **menor valor**.
4. Empate: dodói, fome, sono, sujeira, carinho ou tédio.
5. Para não ficar trocando, o pedido atual só perde a vez se outro estiver **10 pontos abaixo**. Ele acaba quando o valor volta a 60.

## Tempos

| Situação | Proposta |
|---|---|
| Balão na tela | 60 s, depois some e a Home volta ao normal |
| Ignorado | espera quieto, sem choro, sem perder nada |
| Lembrete | a cada 30 min, por 60 s, **sem som** |
| Som | uma vez quando o pedido nasce; no mínimo 10 min entre dois sons |
| Fora da Home ou tela apagada | não acende a tela; aparece quando a Home voltar |
| Dormindo | nenhum pedido |
| Acordado entre 22h e 6h | balão sem som |

Os tempos ficam na RAM. **O save não muda.** Depois de reiniciar, um pedido pode soar uma vez de novo.

Com o decaimento atual (1 ponto a cada 2 min), a fome leva cerca de 42 min para ir de 80 até 59.

Com pedido ativo, ele **não chora** na Home, mesmo com saúde abaixo de 30. Quando o balão some, a cara volta a ser a de hoje, que chora abaixo de 30. Se quiser que ele espere sem choro de verdade, essa regra da Home também precisa mudar.

## Toque

A Home já tem 3 botões (Cuidar, Menu e Lua). Para continuar em 3, **o balão ocupa o lugar da Lua** enquanto há pedido; ela volta depois. Nesse intervalo o atalho para apagar a tela some, mas o tempo de tela continua funcionando.

- Balão: centro (188,70), raio desenhado 27 (cerca de 10 mm na tela).
- Área de toque: raio 32 (cerca de 12 mm), testada antes do carinho.
- Tocar no cachorro continua sendo carinho.
- Tocar no balão só navega; não dá prêmio (o de carinho é o toque de hoje).

## Sons

Volume baixo e até 300 ms, para caber no buffer atual. Meia amplitude em relação aos sons do Cuidar.

| Pedido | Notas e durações |
|---|---|
| Fome | 220→175 Hz 120 ms, pausa 40, 205→160 Hz 120 ms |
| Sono | reusa `JQ_SND_BOCEJO` (300 ms), mais baixo |
| Sujeira | 4 × (1200 Hz 30 ms), pausas de 45 |
| Carinho | Mi5 659 Hz 110 ms, Sol5 784 Hz 170 ms |
| Dodói | Lá4 440 Hz 130 ms, pausa 20, Fá4 349 Hz 150 ms |
| Tédio | Sol4 392 70 ms, Dó5 523 70 ms, pausa 30, Sol5 784 90 ms |

O `sons_pedidos.wav` traz fome, sujeira, carinho, dodói e tédio, nessa ordem. Alto-falantes pequenos perdem graves, então o ronco precisa ser ouvido na placa.

Na implementação, `care_play_sound` precisa aceitar volume (hoje usa 0.85 fixo). `Configs > Sons` continua calando tudo.

## Desenho por código e reaproveitamento

- **Reaproveita:** fundo e clima da Home, sprite `jq_dog_neutro`, sistema de rosto, `ui_button` e ícones `JQI_*`.
- **Novo por código:** nuvem, tigela, bola, mosquinhas, manchas, patinhas, gota, Z, ronco, zoom do carinho e cabeça torta (a mesma técnica do Estudar). Nenhum sprite novo.
- O custo por frame não foi medido.

## Testes

**Conflitos:** nenhum esperado. A lógica vai num `jq_pedidos.h` novo, `jq_nav_home_hit` não muda e a troca da Lua pelo balão fica no renderizador. A exceção é `test_fidget_sound.c`, que precisa dos nomes dos 5 sons novos na lista.

**Novo `test_pedidos.c`:**

- limiar 59 e 60, e doença com saúde alta;
- menor valor vence, empate e folga de 10;
- fronteira 29/30 entre carinho e tédio;
- bola só 10 min depois do coração atendido;
- não pedir quando Comer, Banho ou Brincar recusariam;
- energia baixa nunca pede bola;
- som uma vez, intervalo de 10 min, lembrete sem som;
- dormindo e madrugada;
- cada pedido abre a cena certa, e o carinho não abre cena.

## Decisões (01/01/2027)

1. **Carinho e tédio dividem o `affection`:** de 30 a 59 ele traz a bola, abaixo de 30 pede coração. O save não muda. Depois de um pedido de coração atendido, a bola só pode aparecer 10 min depois, mesmo que o valor já esteja em 30 ou mais (um carinho vale +12), para um pedido não emendar no outro.
2. **O balão ocupa o lugar da Lua** enquanto há pedido.
3. **Tempos:** 60 s na tela, lembrete sem som a cada 30 min, sem som das 22h às 6h.

4. **Sem choro:** na Home e na tela apagada, precisando de cuidado ele fica com a carinha abatida. A reação de choro à bronca continua.

## Como ficou na implementação

Capturas do simulador, com o código desta branch e sem patch:

![implementado](implementado_simulador.png)

- No frio e no calor ele não chega mais perto no pedido de carinho, para o bafo, o suor e a língua não saírem do lugar.
- Quando ele pede Saúde sem estar doente (saúde abaixo de 60), a cena mostra `TUDO BEM!` mas aceita a colher. Essa tela não mudou.
