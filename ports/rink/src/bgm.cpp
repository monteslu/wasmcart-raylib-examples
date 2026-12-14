Music bgm;

void init_bgm() {
  bgm = LoadMusicStream("sfx/theme.ogg");
  // bgm = LoadMusicStream("sfx/peachtea_somewhere_in_the_elevator.ogg");
  PlayMusicStream(bgm);
}
