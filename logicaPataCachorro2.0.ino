int pinLed[5] = {2, 4, 5, 18, 19}; // LEDs
const int botao[3] = {13, 14, 15}; // Botões


int contagemCliques = 0;
bool contando = false;
unsigned long tempoInicioContagem = 0;
const unsigned long intervaloContagem = 3000; // 3 segundos

bool ultimoEstadoBotao = HIGH;

// Controle de ação
bool emAcao = false;
int tipoAcao = 0;
unsigned long tempoInicioAcao = 0;
const unsigned long duracaoAcao = 5000; // 5 segundos

unsigned long ultimoClique = 0;
const unsigned long tempoDebounce = 100;

void setup() {
  for (int x = 0; x <= 4; x++) {
    pinMode(pinLed[x], OUTPUT);
  }
  for (int x = 0; x <= 2; x++) {
    pinMode(botao[x], INPUT_PULLUP);
  }
  Serial.begin(115200); // Debug
}

void loop() {
  int estado0 = digitalRead(botao[0]);  // esquerda
  int estado2 = digitalRead(botao[2]);  // direita
  int estadoBotao = digitalRead(botao[1]); // botão central

  // --- Detecção de cliques ---
  if (estadoBotao == LOW && ultimoEstadoBotao == HIGH && millis() - ultimoClique > tempoDebounce) {
  contagemCliques++;
  ultimoClique = millis();

    if (!contando) {
      contando = true;
      tempoInicioContagem = millis();
    }

    Serial.print("Clique detectado! Total: ");
    Serial.println(contagemCliques);
    delay(100); // debounce
  }
  ultimoEstadoBotao = estadoBotao;

  // --- Verifica se o tempo de contagem acabou ---
  if (contando && millis() - tempoInicioContagem >= intervaloContagem) {
    tipoAcao = contagemCliques;
    contagemCliques = 0;
    contando = false;

    if (tipoAcao > 0) {
      emAcao = true;
      tempoInicioAcao = millis();
      Serial.print("Iniciando ação do tipo: ");
      Serial.println(tipoAcao);
    }
  }

  // --- Executa ação por 5 segundos ---
  if (emAcao) {
    if (millis() - tempoInicioAcao < duracaoAcao) {
      executarAcao(tipoAcao);
    } else {
      emAcao = false;
      tipoAcao = 0;
      pararTudo(); // Desliga LEDs ou sinaliza "parado"
    }
    return; // Prioriza execução da ação, ignora controles laterais
  }

  // --- Controles manuais (esquerda/direita) ---
  if (estado0 == LOW) { // virar para esquerda
    digitalWrite(pinLed[2], LOW);
    for (int nLed = 0; nLed <= 2; nLed++) {
      digitalWrite(pinLed[nLed], HIGH);
      delay(250);
    }
    for (int nLed = 4; nLed >= 0; nLed--) {
      digitalWrite(pinLed[nLed], LOW);
      delay(1);
    }
  } else if (estado2 == LOW) { // virar para direita
    digitalWrite(pinLed[2], LOW);
    for (int nLed = 4; nLed >= 2; nLed--) {
      digitalWrite(pinLed[nLed], HIGH);
      delay(250);
    }
    for (int nLed = 2; nLed <= 4; nLed++) {
      digitalWrite(pinLed[nLed], LOW);
      delay(1);
    }
  } else {
    // Sinalizar que está parado
    digitalWrite(pinLed[2], HIGH);
  }
}

// --- AÇÕES: andar, trotar, pular ---
void executarAcao(int tipo) {
  static unsigned long ultimoTempo = 0;
  static int estado = 0;

  if (millis() - ultimoTempo >= (tipo == 1 ? 500 : 250)) {
    ultimoTempo = millis();

    if (tipo == 1) {
      // ANDAR 
      digitalWrite(pinLed[2], LOW);
      for (int i = 0; i < 5; i++) {
        digitalWrite(pinLed[i], LOW);
      }
      digitalWrite(pinLed[estado], HIGH);
      estado++;
      delay(500);
      if (estado > 4) estado = 0;
    }else if (tipo == 2) {
      digitalWrite(pinLed[2], LOW); // Apaga LED central (sinal de movimento)

      // Apaga todos os LEDs
      for (int i = 0; i < 5; i++) {
        digitalWrite(pinLed[i], LOW);
      }

      // Acende LED atual
      digitalWrite(pinLed[estado], HIGH);

      // Avança pulando um LED
      estado += 2;

      if (estado > 4) estado = 0; 
      delay(250);
 
    }else if (tipo == 3) {
      // PULAR (faz ciclo fixo)
      digitalWrite(pinLed[2], HIGH);
      delay(800);
      digitalWrite(pinLed[2], LOW);
      
      digitalWrite(pinLed[1], HIGH);
      delay(800);
      digitalWrite(pinLed[1], LOW);
    }
  }
}

// --- Finaliza a ação, apaga tudo ---
void pararTudo() {
  for (int i = 0; i < 5; i++) {
    digitalWrite(pinLed[i], LOW);
  }
  digitalWrite(pinLed[2], HIGH); // Pata parada
}
