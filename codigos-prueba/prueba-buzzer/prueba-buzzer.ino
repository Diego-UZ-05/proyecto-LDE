// Sonido de bienvenida de prueba para un buzzer pasivo activo en LOW.
// Usa el pin y el metodo LEDC del codigo de prueba original.

constexpr int BUZZER_PIN = 17;
constexpr int LEDC_BASE_FREQUENCY = 1000;
constexpr int LEDC_RESOLUTION_BITS = 8;

// En este buzzer, LOW activa el sonido y HIGH es el estado de reposo.
// Se detiene el PWM, se desconecta LEDC y se fuerza el pin a HIGH.
void silencio(int duracion) {
  ledcWriteTone(BUZZER_PIN, 0);
  ledcDetach(BUZZER_PIN);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(duracion);
}

// Conecta LEDC, reproduce una nota y despues vuelve al reposo HIGH.
void nota(int frecuencia, int duracion) {
  // El canal se conecta para cada nota y se desconecta al terminar.
  if (!ledcAttach(BUZZER_PIN, LEDC_BASE_FREQUENCY, LEDC_RESOLUTION_BITS)) {
    // Si LEDC no se puede conectar, mantiene el buzzer apagado.
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, HIGH);
    return;
  }

  ledcWriteTone(BUZZER_PIN, frecuencia);
  delay(duracion);
  silencio(55);
}

// Melodia breve y ascendente en Do mayor, con una nota final mas larga.
void sonidoInicio() {
  nota(523, 130);   // Do5
  nota(659, 130);   // Mi5
  nota(784, 160);   // Sol5
  nota(1047, 320);  // Do6: nota de cierre
}

void setup() {
  // Establece el reposo HIGH desde el arranque para evitar un pitido inicial.
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(120);

  // La melodia se reproduce una sola vez.
  sonidoInicio();
}

void loop() {
  // Vacio a proposito: el sonido de inicio no se repite.
}
