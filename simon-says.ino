const int NUM_BUTTONS = 4;
const int MAX_LEVEL = 100;

// Button pins
const int buttonPins[NUM_BUTTONS] = {12, 8, 7, 5};

// LED pins
const int ledPins[NUM_BUTTONS] = {13, 9, 2, 4};

// Different note for each LED
const int tonesArray[NUM_BUTTONS] = {2620, 3300, 3920, 5230};

const int buzzerPin = 3;

int sequence[MAX_LEVEL];

int level = 1;
int score = 0;

void setup()
{
  Serial.begin(9600);

  for(int i=0;i<NUM_BUTTONS;i++)
  {
    pinMode(buttonPins[i],INPUT_PULLUP);
    pinMode(ledPins[i],OUTPUT);
  }

  pinMode(buzzerPin,OUTPUT);

  randomSeed(analogRead(A0));

  Serial.println("SIMON SAYS");
}

void loop()
{
  sequence[level-1] = random(0,4);

  Serial.print("Level ");
  Serial.println(level);

  playSequence();

  if(checkPlayer())
  {
    score++;

    Serial.print("Score: ");
    Serial.println(score);

    winAnimation();

    level++;

    delay(700);
  }
  else
  {
    gameOver();
  }
}

void playSequence()
{
  delay(500);

  for(int i=0;i<level;i++)
  {
    int color = sequence[i];

    digitalWrite(ledPins[color],HIGH);

    tone(buzzerPin,tonesArray[color]);

    delay(500);

    noTone(buzzerPin);

    digitalWrite(ledPins[color],LOW);

    delay(250);
  }
}

bool checkPlayer()
{
  for(int i=0;i<level;i++)
  {
    int pressed = waitForButton();

    digitalWrite(ledPins[pressed],HIGH);
    tone(buzzerPin,tonesArray[pressed]);

    delay(250);

    digitalWrite(ledPins[pressed],LOW);
    noTone(buzzerPin);

    if(pressed != sequence[i])
    {
      return false;
    }
  }

  return true;
}

int waitForButton()
{
  while(true)
  {
    for(int i=0;i<NUM_BUTTONS;i++)
    {
      if(digitalRead(buttonPins[i])==LOW)
      {
        while(digitalRead(buttonPins[i])==LOW);

        delay(25);

        return i;
      }
    }
  }
}

void winAnimation()
{
  for(int i=0;i<NUM_BUTTONS;i++)
  {
    digitalWrite(ledPins[i],HIGH);
  }

  tone(buzzerPin,900);

  delay(250);

  noTone(buzzerPin);

  for(int i=0;i<NUM_BUTTONS;i++)
  {
    digitalWrite(ledPins[i],LOW);
  }
}

void gameOver()
{
  Serial.println("GAME OVER");

  Serial.print("Final Score: ");
  Serial.println(score);

  for(int i=0;i<3;i++)
  {
    tone(buzzerPin,450);
    delay(500);
    tone(buzzerPin,200);
    delay(500);
    noTone(buzzerPin);

    for(int j=0;j<NUM_BUTTONS;j++)
      digitalWrite(ledPins[j],HIGH);

    delay(100);

    for(int j=0;j<NUM_BUTTONS;j++)
      digitalWrite(ledPins[j],LOW);

    delay(100);
  }


  score = 0;
  level = 1;

  delay(1000);
}
