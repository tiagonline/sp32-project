# Weather — Open-Meteo no Juquinha

Decisão (25/12/2026): **Open-Meteo** como fonte principal.

- Grátis, **sem chave**, sem cadastro; JSON leve (~630 bytes na resposta).
- `current` atualiza a cada 15 min (`interval: 900`) — cache com TTL de
  15 min é o ritmo certo, não adianta buscar mais.
- Coordenadas configuráveis em `custom/include/weather_local.h`
  (gitignorado, fora do repo): definir `JQ_WEATHER_LAT`/`JQ_WEATHER_LON`
  como strings. Sem o arquivo, placeholder `0.0`. Timezone
  `America/Sao_Paulo` (ajustar na URL se mudar de fuso).
- Alternativas avaliadas: wttr.in (sem chave, mas JSON pesado/instável),
  OpenWeatherMap (exige chave e cadastro). Open-Meteo ganha pra ESP32.

URL (constante `JQ_WEATHER_URL` em `custom/include/weather.h`):

```
https://api.open-meteo.com/v1/forecast?latitude=<LAT>&longitude=<LON>
  &current=temperature_2m,relative_humidity_2m,apparent_temperature,
           is_day,precipitation,rain,weather_code,wind_speed_10m
  &timezone=America%2FSao_Paulo
```

## Módulo portátil

`custom/include/weather.h` + `custom/src/weather.c` — C11, sem alocação
dinâmica, mesmo código no simulador e na placa:

- Parser mínimo: procura as chaves dentro do objeto `current` (ignora
  `current_units`, que tem as mesmas chaves com valores string).
- Campos: temperatura, sensação, umidade, precipitação, chuva, vento,
  código WMO, `is_day`.
- Mapeamento WMO → condição do cenário (`CLEAR/CLOUDY/RAIN/STORM`) e
  texto PT ("Ensolarado", "Chuva leve", "Tempestade"...). Versão ASCII
  maiúscula pra fonte pixel do renderer, versão com acento pra voz/log.
  Código 0 à noite vira "Céu limpo", não "Ensolarado".
- `raining` = precipitação > 0 ou código de chuva/tempestade → liga a
  variante chuva da Home. `is_day` manda dia/noite quando não chove.
- Cache: TTL 15 min; sem rede, último dado bom vale por até 6 h
  (marcado `stale`, pontinho âmbar na tela Clima); depois invalida e a
  tela mostra "SEM REDE" em vez de número inventado.

Testes: `custom/tests/test_weather.c` (exemplos + `--live` buscando de
verdade). Rodar:

```sh
cd custom && gcc -std=c11 -Wall -Wextra -Werror -Iinclude \
  src/weather.c tests/test_weather.c -o /tmp/test_weather
/tmp/test_weather --live
```

## Simulador/desktop

O renderer v3 busca via `curl` (popen) quando o cache vence — no máximo
1 busca a cada 15 min, ~0,4 s. Override pra screenshot determinística /
teste offline: `JQ_SIM_WEATHER_FILE=arquivo.json`. `JQ_SIM_ENV` continua
mandando no visual quando definido.

## Na placa (ESP32-S3, quando chegar)

Mesmo parser/cache; muda só o transporte:

- `esp_http_client` com HTTPS (`esp_crt_bundle_attach` pra validar o
  certificado do `api.open-meteo.com`), GET na `JQ_WEATHER_URL`,
  resposta (~1 KB) num buffer fixo, `jq_weather_parse` +
  `jq_weather_cache_store`.
- Buscar numa task separada (nunca bloquear o render), só com Wi-Fi
  conectado, respeitando `jq_weather_cache_due`. Falhou → mantém o
  cache (fallback offline já cobre).
- Relógio: `now_s` vem do RTC/NTP do firmware; o TTL só precisa de
  relógio monotônico (`esp_timer_get_time()/1e6` serve).

Limites honestos: dado é de modelo meteorológico em grade (~1–11 km),
não sensor na janela — chuva localizada pode divergir do quintal.
Lat/lon fixos da config local; se o gadget viajar, a localização não
acompanha sozinha (sem GPS na placa Standard).
