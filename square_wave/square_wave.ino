IntervalTimer sampleTimer;

volatile unsigned long sample_count = 0;

const float frequency = 440; //your desired frequency

const float sample_rate = 44000; //sample rate in Hz (needs to be a float for later division)

//these are all constants that would be calculating ahead of time;
//rather than calculate them manually, I simplified the process of a human choosing a frequency with these calculated at compile time.
const float sample_rate_size = 1000000/sample_rate; //microsecond length of a one sample
const float wave_period = sample_rate/frequency; //number of samples of desired frequency at sample rate
const float half_period = wave_period / 2; //necessary for square wave logic 

void setup() {
  // put your setup code here, to run once:
  pinMode(14, OUTPUT);
  pinMode(15, OUTPUT);
  pinMode(16, OUTPUT);

  digitalWrite(LED_BUILTIN, HIGH);

  sampleTimer.begin(writeSample, sample_rate_size); 
}

void writeSample(){
  
  //this takes a counter of the number of elapsed samples and divides it by the number of samples in half a period of the square wave
  //if the truncated integer of this division is odd, the output pins should have a high signal
  //if it is even, the output pins should have a low signal
  //this results in a square wave
  if(static_cast<uint32_t>(sample_count / half_period) & 1){
    digitalWriteFast(16, 1);
    digitalWriteFast(15, 1);
    digitalWriteFast(14, 1);
  }else{
    digitalWriteFast(16, 0);
    digitalWriteFast(15, 0);
    digitalWriteFast(14, 0);
  }

  sample_count += 1;

  //decided not to manually reset it; it's an unsigned integer, just let it overflow (it would take over a day to overflow anyways at 44kHz)
  ////increments the counter, resets it if it gets too high
  // if(sample_count == 44000){
  //   sample_count = 0;
  // } 
}

void loop() {
  // put your main code here, to run repeatedly:

}
