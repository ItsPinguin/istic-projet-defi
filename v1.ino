#include <string.h>

const int X  = A4;
const int Y  = A5;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
}

 
/* Adapté de : https://forum.arduino.cc/t/serial-input-basics-updated/382007/3 */
const int sizeReceiveBuffer = 64; // taille max d'un message reçu
char messagePartiel[sizeReceiveBuffer]; // tableau contenant les charactères du message en cours de reception
char messageRecu[sizeReceiveBuffer]; // tableau contenant le message reçu (NE PAS UTILISER)
bool receptionEnCours = false; // Est-ce que nous sommes en train de recevoir un message ?
int idx = 0; // Indice du prochain caractère à stocker dans messagePartiel

char* recevoirMsg(char start, char end){
  bool messageTermine = false;
  
  while (Serial.available() > 0 /* && TODO */) {
      // caractère reçu de l'ordinateur
      char rb = Serial.read();
      
      
      if (!receptionEnCours && rb == start){
          // TODO
      } 
      
      if (receptionEnCours) {
        // TODO

        // A conserver pour éviter les débordements du tableau
        if (idx >= sizeReceiveBuffer) idx = sizeReceiveBuffer - 1;
        
        if (rb == end)  {
            messagePartiel[idx] = '\0'; // terminate the string // Ne pas toucher
            strcpy(messageRecu, messagePartiel); // Ne pas toucher
            
            // TODO

        }
      }
  }

  if (messageTermine) {
    return messagePartiel;
  } else {
    return NULL;
  }
}

void loop() {
  int data_x = analogRead(X);
  int data_y = analogRead(Y);
  Serial.print("<");
  Serial.print(data_x);
  Serial.print(",");
  Serial.print(data_y);
  Serial.print(">");
  delay(10);
}
