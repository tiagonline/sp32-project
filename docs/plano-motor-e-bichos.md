# Plano — separar motor e bichos

Pedido do Ti em 29/12/2026: vários bichos sobre a mesma base, em vez de
o Juquinha estar amarrado no código inteiro. Este plano não muda código;
ele define a ordem segura da refatoração.

## Ideia central

O produto vira uma plataforma de bichinhos virtuais com agente de IA:

- **Motor** (igual pra todos): necessidades, humor, tempo, cuidado,
  conversa com o Muse, navegação, menus, Configs, fidgets, minijogos,
  sono de bateria, carregamento, clima, céu vivo, sons, vibração e save.
- **Bicho** (troca): identidade, desenho/corpo, rosto, expressões,
  animações próprias, comidas, cenário de casa, sons característicos,
  personalidade e textos curtos.
- **Juquinha** é o primeiro bicho da base, não o motor.

## O que já está bem separado hoje

- `custom/src/juquinha.c` + `custom/include/juquinha.h`: necessidades,
  emoções, eventos e lip-sync em lógica pura. É o embrião do motor,
  mas ainda carrega nomes/telas do Juquinha.
- `jq_face.h`: parâmetros de expressão (olho, boca, sobrancelha, olhar)
  já são genéricos; o desenho final do rosto é específico do caramelo.
- `jq_care_scenes.h`: regras de Comer/Banho/Saúde/Dormir separadas do
  desenho; cardápio ainda é fixo.
- `jq_status.h`, `jq_configs.h`, `jq_sky.h`, `jq_ui.h`, fidgets e
  minijogos são quase todos motor, sem depender da espécie.

## O que está amarrado no Juquinha

- `custom/src/muse_pixel_juquinha_v3.c` (renderer, ~4.700 linhas):
  desenha corpo, cenários, cenas de cuidado, Home e telas chamando a
  arte do caramelo direto.
- `assets/juquinha_art_v3.h`: arte do corpo/cenários do Juquinha.
- Textos e personalidade espalhados (frases, tom, nomes de comida).
- Save atual guarda necessidades sem dizer de qual bicho são.

## Desenho alvo

### 1. Definição do bicho (`pet_def_t`)

Uma ficha por espécie, só dados e ponteiros de desenho:

```c
typedef struct {
    const char *id;          /* "juquinha", "dino", ... */
    const char *name;        /* nome exibido */
    const pet_palette_t *palette;
    const pet_body_t *body;  /* grade/sprite + partes animáveis */
    const pet_face_map_t *face; /* onde ficam olho/focinho/boca */
    const pet_foods_t *foods;   /* cardápio + preferências */
    const pet_home_t *home;     /* cenário da Home */
    const pet_voice_t *voice;   /* sons e frases curtas */
    pet_personality_t personality; /* ritmos: fome, sono, carinho... */
} pet_def_t;
```

Regra: motor nunca pergunta "é o Juquinha?". Ele lê a ficha ativa.
Comportamento especial de espécie entra como dado (ritmo, preferência,
animação), não como `if` espalhado.

### 2. Motor (`pet_engine`)

- Estado: necessidades, emoção, sono, save, eventos de cuidado.
- Entradas: toque, BOOT, tempo, estado do agente (ouvindo/pensando/
  falando/erro), clima, bateria.
- Saídas: expressão alvo, cena atual, sons/vibração pedidos, tom pra IA.
- Sem desenho e sem nome de espécie.

### 3. Renderer por partes

O renderer desenha em camadas, sempre na mesma ordem:

1. cenário (da ficha: pomar do Juquinha, vale do Dino Bracinho...);
2. corpo do bicho (da ficha), com respiração/balanço do motor;
3. rosto por parâmetros (olho/boca/sobrancelha) na geometria da ficha;
4. efeitos (corações, espuma, suor, fumacinha, Zzz);
5. interface (botões, relógio, bateria, balão, cartel).

## Ordem segura da refatoração

Cada etapa termina com as suítes verdes, screenshot igual ao anterior
e nada de mudança visual sem o Ti aprovar. Refatoração boa aqui é a
que ninguém vê.

1. **Congelar o comportamento atual**
   - Prints de referência das telas principais e suítes atuais como
     rede de segurança.
   - Aceite: qualquer etapa seguinte compara print a print.

2. **Ficha do Juquinha sem trocar desenho**
   - Criar `pet_def_t` e a ficha `juquinha` apontando pra arte, cores,
     comidas e ritmos atuais.
   - Renderer passa a ler da ficha onde hoje lê constante solta.
   - Aceite: telas idênticas, testes verdes.

3. **Motor com nome neutro**
   - Renomear núcleo `jq_*` do bichinho pra `pet_*` mantendo apelidos
     temporários, ou manter `jq_` como prefixo do motor e documentar.
     Decisão do Ti: nome bonito x menos churn.
   - Necessidades ganham ritmos vindos da ficha (ex.: Dino Bracinho come
     mais, gato pede menos carinho).
   - Aceite: comportamento do Juquinha igual, número por número.

4. **Rosto por geometria da ficha**
   - `jq_face_t` (parâmetros) continua; posições de olho/focinho/boca
     e cores saem da ficha.
   - Aceite: expressões do Juquinha idênticas nos prints.

5. **Cardápio e cenas por ficha**
   - Comidas viram lista da ficha, com preferência (gosta/odeia) que
     mexe no humor.
   - Cenas Comer/Banho/Saúde/Dormir desenham o corpo da ficha; cenário
     da cena pode variar por espécie depois.
   - Aceite: cenas atuais iguais; trocar a lista muda o cardápio sem
     tocar no motor.

6. **Save versionado por bicho**
   - Save ganha versão + `id` do bicho; migrar save atual pra
     `juquinha` sem perder necessidades.
   - Trocar de bicho não apaga o outro: cada um guarda seu estado.
   - Aceite: teste de migração e de ida/volta entre dois bichos.

7. **Segundo bicho de prova: Dino Bracinho**
   - Decisão do Ti em 29/12/2026: o bicho de prova é um **T-rex**,
     porque o Tonho vai adorar. É bem diferente do caramelo (cabeção,
     bracinho curto, rabo, dente pra fora) e entra só com ficha nova
     + arte, sem tocar no motor.
   - Se precisar mexer no motor, a ficha está incompleta: corrigir a
     ficha, não remendar com `if`.
   - Aceite: os dois bichos rodam no simulador trocando por Configs ou
     por variável de simulação, prints aprovados pelo Ti.

8. **Escolha do bicho na interface**
   - Só depois da prova: tela de escolha nas Configs ou na primeira
     abertura, com nome do bicho e do agente.
   - Aceite: mockup aprovado antes de código, como sempre.

## Fora do plano por enquanto

- Loja/pacotes de bichos baixáveis pelo microSD (a ficha deixa a porta
  aberta; formato de pacote é decisão futura).
- Bichos com corpo muito diferente do formato redondo 47×47 (cobra,
  polvo): a grade pode crescer depois, sem travar a base.
- Voz/persona do agente por bicho no Muse: o tom já sai do humor;
  persona completa é conversa de produto, não de refatoração.

## Riscos e cuidados

- Renderer é o arquivo grande: mexer em fatias pequenas, sempre com
  print antes/depois.
- Nada de refatorar junto com feature nova: uma coisa por vez, senão
  bug não tem dono.
- Hardware ainda não chegou: refatoração é no simulador; prova na
  placa continua sendo a do passo 8 da instalação.
- GitHub só com o "Sobe pro GitHub" do Ti, como sempre.
