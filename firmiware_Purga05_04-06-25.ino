/*
PROJETO AUTOMAÇÃO E CONTROLE DO SISTEMA DE PURGA AUTOMÁTICO E MANUAL
AUTOR: ENG. FELIX BEZERRA
EMPRESA: ELETRONEVES MECATRÔNICA
DATA: 19/11/2023
VERSÃO: 1.0 - Rev5
ATUALIZAÇÕES:
04/06/2025- SUBSTITUIR SENSOR DE TEMPERATURA POR SENSOR Ds18b20 / Implementar acompanhamento pela serial dos acionamento;
*/

//#include <lm35.h>

//lm_t sen1 (A7); 

const int buttonAbre         = 3;                      // Define a entrada 1 do CLP
const int abreValvula        = A0;                     // Define a saída relé 1 do CLP
const int buttonFecha        = 4;                      // Define a porta para a entrada 2
const int fechaValvula       = 7;                      // Define a porta para a saída 2

unsigned long tempoAnterior  = 0;                      // Variável para armazenar o tempo anterior
unsigned long intervalo      = 15000;                   // Intervalo de 15 segundos para Abrir as Válvulas
unsigned long intervalo2     = 20000;                   // Intervalo de 20 segundos para Fechar as Válvulas
unsigned long espera         = 1200000;                  // Tempo de espera 30min(1800000)20min(1200000)

void setup() {

  Serial.begin(9600);
  Serial.println("Inicializando...");
  preparaSensorAHT();
  
  pinMode(buttonAbre, INPUT);                        
  pinMode(abreValvula, OUTPUT);          
  pinMode(buttonFecha, INPUT);              
  pinMode(fechaValvula, OUTPUT);          

  // Inicia a purga imediatamente antes do ciclo começar...
  acionarSaida(intervalo, abreValvula);                // Abrindo  a válvula por 5 segundos...
  acionarSaida(intervalo, fechaValvula);               // Fechando a válvula por 5 segundos...

}
  
void loop() {

    
  monitoraSensorAHT();
  
  //=================MODO MANUAL ABRE/FECHA VALVULA===============================================
  
  // Verifica se a botão de abrir está pressionada e botão de fechar não esta pressionado junto...
    if (digitalRead(buttonAbre) == HIGH && digitalRead(buttonFecha) == LOW) {
    digitalWrite(abreValvula, HIGH);  // Liga a saída 1
    } else {
      digitalWrite(abreValvula, LOW);   // Desliga se botão não estiver pressionada
    }
  
     // Verifica se a botão de fechar está pressionada e botão de abrir não esta pressionado junto...
    if (digitalRead(buttonFecha) == HIGH && digitalRead(buttonAbre) == LOW) {
    
    digitalWrite(fechaValvula, HIGH);  // Liga a saída 2
    }else {
      digitalWrite(fechaValvula, LOW);   // Desliga se botão não estiver pressionada
      }


  //==================MODO AUTOMÁTICO DO CICLO DE PURGA===========================================
 
    // Verifica se nenhuma entrada está pressionada
    if (digitalRead(buttonAbre) == LOW && digitalRead(buttonFecha) == LOW) {
        unsigned long tempoAtual = millis();

    // Verifica se passaram 15 segundos desde o último ciclo
    if (tempoAtual - tempoAnterior >= espera) {
        acionarSaida(intervalo, abreValvula);   // Abrindo  a válvula por 5 segundos...
        acionarSaida(intervalo2, fechaValvula);  // Fechando a válvula por 5 segundos...
        // Atualiza o tempo anterior para o momento atual
        tempoAnterior = millis();
      }
    }
}


//=============================FUNÇÃO SET/RESET TEMPO============================================
void acionarSaida(unsigned long duracao, int pino) {
      digitalWrite(pino, HIGH);                             // Liga o pino
      unsigned long tempoInicio = millis();
      while (millis() - tempoInicio < duracao) {
      // Aguarda a duração
   }
      digitalWrite(pino, LOW);                             // Desliga o pino após a duração
}
