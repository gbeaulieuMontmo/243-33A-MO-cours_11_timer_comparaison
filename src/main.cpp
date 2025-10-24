//Configuration des timer0, 1 et 2 pour émmettre différentes fréquences. 
//Les timers fonctionneront en mode comparaison Clear Timer on Compare (CTC).
// timer0 aura une fréquence de 2kHz. Cette fréquence servira à émettre une onde de 1kHz sur la broche 8

// timer1 aura une fréquence de 1Hz. Cette fréquence servira à faire allumer la DEL 13 à une fréquence de 
// 0.5 Hz 

// timer2 aura une fréquence de 8kHz. Cette fréquence servira à émettre une onde de 4kHz sur la broche 9

#include <Arduino.h>
#include <bits_manip.h>

#define DEL PB7 //Pin 13 sur une carte Arduino
#define TIMER0_PIN PH5 //Pin 8 sur une carte Arduino
#define TIMER2_PIN PH6 //Pin 9 sur une carte Arduino

//Variables toggle utilisées dans les interruptions des temporisateurs
//Rappel: une variable volatile peut être modifiée dans une interruption.
volatile int iToggle0 = 0;
volatile int iToggle1 = 0;
volatile int iToggle2 = 0;

void setup()
{
  
  //On mets les broches en sorties
  DDRH |= (1 << TIMER0_PIN); //On configure la pin du timer0 comme sortie
  DDRH |= (1 << TIMER2_PIN); //On configure la pin du timer2 comme sortie
  DDRB |= (1 << DEL); //On configure la pin de la LED comme sortie


  //On désactive les interruptions le temps de régler les temporisateurs.
  noInterrupts();

  //******************************************
  //Configuration du timer0 à 2kHz.
  //******************************************
  TCCR0A = 0;//On mets la configuration du timer0 à 0
  TCCR0B = 0;
  TCNT0  = 0;//On initialise la valeur du temporisateur à 0.
  
  //Calcul du nombre de fois où il faut compter pour avoir 2KHz
  //Fréquence CPU = 16 MHz
  //Diviseur programmable choisi = 64
  //Freq CPU / Diviseur = 16*10^6 / 64 = 250000
  //Fréquence voulue = 2kHz
  //250000 / 2000 = 125 comme 125 < 256 la valeur est bonne.
  //On charge donc le registre de comparaison avec 125 - 1 car le compte commence
  //à 0.
  OCR0A = 124;
  //On active le mode CTC en mettant le bit WGMx1 du registre TCCRxA à 1 
  TCCR0A |= (1 << WGM01); 
  //On mets à 1 le bit CSx1 et CSx0 du registre TCCR0B  pour sélectionner le diviseur programmable voulu.
  TCCR0B |= (1 << CS01) | (1 << CS00);   
  //On active l'interruption de comparaison grace au bit OCIExA dans le registre TIMSKx
  TIMSK0 |= (1 << OCIE0A);


  //******************************************
  //Configuration du timer1 à 1Hz.
  //******************************************
  TCCR1A = 0;//On mets la configuration du timer1 à 0.
  TCCR1B = 0;
  TCNT1  = 0;//On initialise la valeur du temporisateur à 0.
  
  //Calcul du nombre de fois où il faut compter pour avoir 1Hz
  //Fréquence CPU = 16 MHz
  //Diviseur programmable choisi = 1024
  //Freq CPU / Diviseur = 16*10^6 / 1024 = 15625
  //Fréquence voulue = 1Hz
  //15625 / 1 = 15625 comme 15625 < 65536 la valeur est bonne.
  //On charge donc le registre de comparaison avec 15625 - 1 car le compte commence
  //à 0.  
  OCR1A = 15624;
  //On active le mode CTC en mettant le bit WGMx2 du registre TCCRxB à 1 
  TCCR1B |= (1 << WGM12);
  //On mets à 1 le bit CSx2 et CSx0 du registre TCCR1B pour sélectionner le diviseur programmable voulu.
  TCCR1B |= (1 << CS12) | (1 << CS10);  
  //On active l'interruption de comparaison grace au bit OCIExA dans le registre TIMSKx
  TIMSK1 |= (1 << OCIE1A);



  //******************************************
  //Configuration du timer2 à 8kHz.
  //******************************************
  TCCR2A = 0;//On mets la configuration du timer1 à 0.
  TCCR2B = 0;
  TCNT2  = 0;//On initialise la valeur du temporisateur à 0.

  //Calcul du nombre de fois où il faut compter pour avoir 8kHz
  //Fréquence CPU = 16 MHz
  //Diviseur programmable choisi = 8
  //Freq CPU / Diviseur = 16*10^6 / 8 = 200000000
  //Fréquence voulue = 8kHz
  //200000000 / 8000 = 250 comme 250 < 255 la valeur est bonne.
  //On charge donc le registre de comparaison avec 250 - 1 car le compte commence
  //à 0.  
  OCR2A = 249;
  //On active le mode CTC en mettant le bit WGMx1 du registre TCCRxA à 1 
  TCCR2A |= (1 << WGM21);
  //On mets à 1 le bit CSx1 du registre TCCR2B pour sélectionner le diviseur programmable voulu.
  TCCR2B |= (1 << CS21);   
  //On active l'interruption de comparaison grace au bit OCIExA dans le registre TIMSKx
  TIMSK2 |= (1 << OCIE2A);

  //On réactive les interruptions.
  interrupts();

}

 //******************************************
 //Routine d'interruption de comparaison (CTC) du timer0
 //******************************************
ISR(TIMER0_COMPA_vect)
{
  //Vient dans l'interruption chaque fois que le comparateur arrive à 124. Comme il faut deux cyle de 
  //comparaison pour faire le cycle complet de l'onde (cycle haut-bas) alors l'onde est donc
  //deux fois plus lente que le temporisateur.
  //Fréquence du timer = 2kHz 
  //Fréquence de l'onde = 2kHz / 2 = 1kHz
  if (iToggle0){
    PORTH |= (1 << TIMER0_PIN); //On mets la pin du timer0 à HIGH
    iToggle0 = 0;
  } else {
    PORTH &= ~(1 << TIMER0_PIN); //On mets la pin du timer0 à LOW
    iToggle0 = 1;
  }
}

 //******************************************
 //Routine d'interruption de comparaison (CTC) du timer1
 //******************************************
ISR(TIMER1_COMPA_vect)
{
  //Vient dans l'interruption chaque fois que le comparateur arrive à 15624. Comme il faut deux cyle de 
  //comparaison pour faire le cycle complet de l'onde (cycle haut-bas) alors l'onde est donc
  //deux fois plus lente que le temporisateur.
  //Fréquence du timer = 1Hz 
  //Fréquence de l'onde = 1Hz / 2 = 0.5Hz
  if (iToggle1){
    PORTB |= (1 << DEL); //On mets la pin de la DEL à HIGH
    iToggle1 = 0;
  } else {
    PORTB &= ~(1 << DEL); //On mets la pin de la DEL à LOW
    iToggle1 = 1;
  }
}

 //******************************************
 //Routine d'interruption de comparaison (CTC) du timer2
 //******************************************
ISR(TIMER2_COMPA_vect)
{
  //Vient dans l'interruption chaque fois que le comparateur arrive à 249. Comme il faut deux cyle de 
  //comparaison pour faire le cycle complet de l'onde (cycle haut-bas) alors l'onde est donc
  //deux fois plus lente que le temporisateur.
  //Fréquence du timer = 8kHz 
  //Fréquence de l'onde = 8kHz / 2 = 4kHz
  if (iToggle2){
    PORTH |= (1 << TIMER2_PIN); //On mets la pin du timer2 à HIGH
    iToggle2 = 0;
  } else {
    PORTH &= ~(1 << TIMER2_PIN); //On mets la pin du timer2 à LOW
    iToggle2 = 1;
  }
}


void loop()
{
  //Rien ici. Tout est fait dans les interruptions.
}
