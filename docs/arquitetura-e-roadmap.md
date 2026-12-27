# Arquitetura e roadmap

## Camadas

1. **SDK oficial (não reinventar)**: board driver da 1.75 (`s3n`),
   LVGL, touch, mic/speaker, Wi-Fi, pareamento/token Muse, push-to-talk,
   legendas, settings, light sleep, `sound.play`, comandos customizados
   via `link.register` + `main/app.c`.
2. **Nossa UI (custom/)**: 8 telas pixel art, swipe, cenários do SD,
   sprite do Juquinha por código, AOD.
3. **Personalidade (custom/)**: máquina de estados de humor/emoção
   (fome, sono, carinho, bronca, hora do dia), reações, lip-sync.
4. **Voz**: nota de voz (SDK) → resposta texto; evoluir pra TTS
   (`start_tts`) e/ou chamada ao vivo (`CONFIG_MUSE_REALTIME_VOICE`,
   experimental). Wake word local (`MUSE_WAKEWORD=1`, "Hey Muse" de
   fábrica; "Juquinha" exige modelo novo — investigar).
5. **Integrações**: agenda/contas via Muse (o gadget fala com o Muse,
   que já tem os conectores); luzes Smart Life e ponte PC Aquário são
   projetos à parte que o Muse orquestra.

## Onde entra código customizado no SDK

- UI/avatar: `sdk/esp32/main/` (pixel_avatar.c, mg_face*.c, app.c) e
  `sdk/esp32/avatar/` — estudar antes de mexer; preferir overlay/patch
  documentado em `custom/` a editar o snapshot sem registro.
- Simulador: `sdk/esp32/simulator/` pra desenvolver a cara sem placa.
- Comandos próprios: `link.register` + handler em `main/app.c`
  (ver `sdk/esp32/AGENTS.md`, seção Adding a command).
- Wake word: `sdk/esp32/components/muse_wakeword/` (+ models/README).
- TTS: `start_tts` em `components/muse/muse_chat_session.cpp`.

## Roadmap

- [ ] **Fase 0 (antes da placa)**: simulador rodando; sprite/emoções v1;
      cenários pixel art exportados; AOD desenhado.
- [ ] **Fase 1 (placa chegou)**: web flasher oficial, parear, testar
      mic/speaker/touch/bateria/Wi-Fi. Foto/vídeo pro conteúdo.
- [ ] **Fase 2**: compilar SDK sem mexer (`board.sh build s3n`),
      gravar, confirmar igual ao oficial. Depois wake word + calls.
- [ ] **Fase 3**: UI Juquinha (8 telas, sprite, emoções, AOD, lip-sync).
- [ ] **Fase 4**: personalidade + memória de convívio; TTS/voz ao vivo.
- [ ] **Fase 5**: SD (assets, MP3 alto-falante), TamaPoke alternativo,
      cases com a geek, luzes/PC quando destravarem.

## Não comprovado (não prometer)

- Wake word rodando na 1.75 (comprovado em SenseCAP Watcher e BOX-3).
- Palavra de ativação "Juquinha" (modelo é "Hey Muse").
- SD usado pelo firmware do SDK (slot existe no hardware; suporte no
  SDK não confirmado — provavelmente código nosso via SDMMC/SPI).
- Qualidade do mic pra português em ambiente real (testar na chegada).
