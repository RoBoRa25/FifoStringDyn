#include <FifoStringDyn.h>

FifoStringDyn q;

void setup() {
  Serial.begin(115200);
  // Push di alcune stringhe
  q.push("uno");
  q.push("due");
  q.push("tre");

  // Peek non distruttivo
  String front;
  if (q.peek(front)) {
    Serial.print("Primo elemento: ");
    Serial.println(front);
  }

  // Pop e stampa di tutti gli elementi
  String s;
  while (q.pop(s)) {
    Serial.print("Pop: ");
    Serial.println(s);
  }

  // Stato finale
  Serial.print("Coda vuota? ");
  Serial.println(q.isEmpty() ? "si" : "no");
}

void loop() {
  // Esempio: aggiungi periodicamente elementi
  static unsigned long last = 0;
  if (millis() - last > 1000) {
    last = millis();
    q.push("tick");
    String s;
    if (q.pop(s)) {
      Serial.print("Tick pop: ");
      Serial.println(s);
    }
  }
}
