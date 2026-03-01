#include <utility>
#include <complex>
#include <vector>
#include <array>




IntervalTimer sampleTimer;

volatile unsigned long sample_count = 0;

volatile uint16_t integer_output = 0;

volatile uint16_t frequency = 440;

const float pi = 3.141592653589;

const float sample_rate = 44000; //sample rate in Hz (needs to be a float for later division)

const float sample_rate_size = 1000000/sample_rate; //microsecond length of a one sample

void setup() {
  // put your setup code here, to run once:
  for(int i = 0; i <= 9; i++){
    pinMode(i, OUTPUT);
  }

  digitalWrite(LED_BUILTIN, HIGH);

  sampleTimer.begin(writeSample, sample_rate_size); 
}


void writeSample(){

  integer_output = 512 +(512 * std::sin((sample_count * pi * 523.25 / 22000)));


  if(integer_output > 1023){
    integer_output = 1023;
  }

  for(uint8_t i = 0; i <= 9; i++){
    if(integer_output & (1 << i)){
      digitalWriteFast(i, HIGH);
    }else{
      digitalWriteFast(i, LOW);
    }
  }

  //NEED TO DO SOMETHING TO OUTPUT BUT IT DEPENDS ON DIGITAL BITS AND PIN LAYOUT
  //BUT BASICALLY digitalWriteFast(pin, data), WITH DATA PULLED FROM output_buffer[sample_count & 4095] 
  sample_count += 1;
  
  

  //decided not to manually reset it; it's an unsigned integer, just let it overflow (it would take over a day to overflow anyways at 44kHz)
  ////increments the counter, resets it if it gets too high
  // if(sample_count == 44000){
  //   sample_count = 0;
  // } 
}

void loop() {
  
}
