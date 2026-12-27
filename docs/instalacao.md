# Como instalar na placa (guia pro Ti)

Duas rotas. A primeira não compila nada e serve pra testar a placa assim
que ela chegar. A segunda é o nosso firmware Juquinha compilado.

## Antes de tudo

1. **Token do SDK**: criar em https://gadgets.muse.ai/settings/sdk-tokens
   (começa com `mgst_`). É pessoal, não compartilhar nem commitar.
2. **Cabo USB-C de dados** (não só de carga — é a causa nº 1 de falha).
3. Conferir a bateria: conector MX1.25 e polaridade (vermelho +, preto −)
   antes de plugar. Sem bateria, roda no USB-C.

## Rota 1 — Firmware oficial pelo navegador (web flasher)

1. Chrome ou Edge no computador (Web Serial; Firefox/Safari não servem).
2. Plugar a placa no USB-C.
3. Abrir https://meta.github.io/muse-gadget-sdk/
4. Escolher a placa **Waveshare ESP32-S3-Touch-AMOLED-1.75**
   (sem o C — a nossa é a Standard com SD).
5. **Connect & install**, escolher a porta serial da placa.
6. Quando pedir, colar o token — ele vai pra placa pelo USB.
   Não marcar "lembrar token" se não quiser ele salvo no navegador.
7. Parear: app Muse > Settings > Devices > Developer mode >
   Allow community devices; depois Settings > Devices > Add Device,
   escolher `MuseGadget-XXXXXX` e confirmar no aparelho.
   Verde = conectado. Laranja = pronto pra setup; azul respirando =
   esperando confirmação; amarelo piscando = reconectando;
   roxo = não pareado; vermelho piscando = erro.
8. Testar: segurar pra falar (push-to-talk), soltar, ler a legenda.
   Resposta é texto por padrão; voz ao vivo é experimental e só no
   firmware compilado com a opção ligada.

Limite dessa rota: a imagem do web flasher **não tem wake word**
(escuta ativa). Pra isso, rota 2.

## Rota 2 — Nosso firmware compilado

Pré-requisitos: ESP-IDF **v6.0.3** (o SDK não suporta outra versão),
target `esp32s3`. Documentado pra macOS/Linux; no Windows usar o
instalador da Espressif + shell do ESP-IDF, ou Docker
`espressif/idf:v6.0.3`. Na prática: o Juquinha compila aqui e entrega o
binário; o Ti só grava pelo cabo (ou a gente grava junto, passo a passo).

```sh
# token fora do repositório, só seu
mkdir -p ~/.config/muse-gadgets && chmod 700 ~/.config/muse-gadgets
printf 'CONFIG_GADGET_SDK_TOKEN=mgst_SEU_TOKEN\n' \
  > ~/.config/muse-gadgets/sdkconfig.sdk_token
chmod 600 ~/.config/muse-gadgets/sdkconfig.sdk_token

git clone https://github.com/meta/muse-gadget-sdk
cd muse-gadget-sdk/esp32

# s3n = Waveshare 1.75 sem C (a nossa). s3 = 1.75C. Não trocar!
tools/muse/board.sh build s3n

# com wake word "Hey Muse" + chamada de voz ao vivo (escuta ativa):
MUSE_WAKEWORD=1 MUSE_CALLS=1 tools/muse/board.sh build s3n

# gravar (trocar PORT pela porta real: /dev/ttyACM0 no Linux, COMx no Windows)
tools/muse/board.sh flash s3n PORT
```

Se não conectar pra gravar: segurar **BOOT**, tocar **RESET**, soltar BOOT.

Depois de gravar, parear igual à rota 1. Wake word liga no aparelho em
Settings > Sound > Wake word (ou `>wake.on` no serial).

## Trocar de firmware (TamaPoke etc.)

Um firmware por vez na flash. Trocar = regravar pelo cabo/web flasher.
O microSD guarda assets/sprites e fica no cartão entre trocas.
Voltar pro oficial é sempre possível pela rota 1.

## Fontes (conferidas em 24/12/2026)

- Repo: https://github.com/meta/muse-gadget-sdk (esp32/README.md, AGENTS.md)
- Web flasher: https://meta.github.io/muse-gadget-sdk/
- Token: https://gadgets.muse.ai/settings/sdk-tokens
- Guia da placa: https://www.hackshop.dev/build/waveshare-esp32-s3-touch-amoled-1-75
