//#include <avr/io.h>
//#include <util/delay.h>

void setup() {
  // put your setup code here, to run once:
  PORTB = 0x00;
  PORTD = 0x00;
  DDRB = 0xFF; // sinalizar saida 
  DDRD = 0xFF; // sinalizar saida
}


// PB0 verde
// PB1 amarelo
// PB2 vermelho

// PD7 verde
// PD6 vermelho


void loop() {
  // put your main code here, to run repeatedly:

  PORTB = 0b00000001;
  PORTD = 0b01000000;
  delay(1000*10);
  
  PORTB = 0b00000010;
  delay(1000*2);
  
  PORTB = 0b00000100;
  PORTD = 0b10000000;
  delay(1000*10);

}

//int main(void){
//  setup();
//  while(1) loop();
//  return 0;
//}
