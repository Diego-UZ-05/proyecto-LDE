constexpr int BUZZER_PIN = 17;

void silencio(int duracion) {
  ledcWriteTone(BUZZER_PIN, 0);
  ledcWrite(BUZZER_PIN, 255);  // Nivel alto: reposo para entrada activa en bajo
  delay(duracion);
}

void nota(int frecuencia, int duracion) {
  ledcWriteTone(BUZZER_PIN, frecuencia);
  delay(duracion);
  silencio(80);
}

void setup() {
  ledcAttach(BUZZER_PIN, 1000, 8);

  // Deja la entrada en reposo antes de empezar
  silencio(300);
}

void loop() {
  nota(784, 180);   // Sol
  nota(988, 180);   // Si
  nota(1175, 180);  // Re agudo
  nota(988, 180);   // Si
  nota(1175, 500);  // Re agudo largo

  silencio(2500);   // Pausa y repite
}