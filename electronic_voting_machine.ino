Code: 
#include <SPI.h> 
#include <MFRC522.h> 
#include <LiquidCrystal.h> 
// ---------------- LCD ---------------- 
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5); 
// ---------------- RFID ---------------- 
#define SS_PIN 10 
#define RST_PIN 9 
MFRC522 rfid(SS_PIN, RST_PIN); 
// ---------------- PINS ---------------- 
#define BTN_C1 2 
#define BTN_C2 3 
#define BTN_C3 4 
#define RESET_BTN 5 
#define GREEN_LED 6 
#define RED_LED 7 
#define BUZZER 8 
// ---------------- SETTINGS ---------------- 
#define LONG_PRESS_TIME 2000 
// ---------------- VOTER STRUCT ---------------- 
struct Voter { 
const char* name; 
byte uid[4]; 
bool voted; 
}; 
// ---------------- VOTER DATABASE ---------------- 
Voter voters[] = { 
{"Bisma",  {0x93, 0x51, 0x4F, 0x56}, false}, 
{"Sama",   {0xD3, 0xCE, 0x91, 0x03}, false}, 
{"Ayesha",{0x87, 0xF4, 0x91, 0x03}, false} 
}; 
const int TOTAL_VOTERS = sizeof(voters) / sizeof(voters[0]); 
// ---------------- VARIABLES ---------------- 
11 
12 
 
bool accessGranted = false; 
int currentVoter = -1; 
 
int voteCount[3] = {0, 0, 0}; 
int totalVotes = 0; 
 
// ---------------- SETUP ---------------- 
void setup() { 
 
  pinMode(BTN_C1, INPUT_PULLUP); 
  pinMode(BTN_C2, INPUT_PULLUP); 
  pinMode(BTN_C3, INPUT_PULLUP); 
  pinMode(RESET_BTN, INPUT_PULLUP); 
 
  pinMode(GREEN_LED, OUTPUT); 
  pinMode(RED_LED, OUTPUT); 
  pinMode(BUZZER, OUTPUT); 
 
  lcd.begin(16, 2); 
  lcd.clear(); 
  lcd.print("Secure EVM"); 
  lcd.setCursor(0, 1); 
  lcd.print("Machine"); 
 
  SPI.begin(); 
  rfid.PCD_Init(); 
 
  delay(3000); 
  showScanMessage(); 
} 
 
// ---------------- LOOP ---------------- 
void loop() { 
 
  if (digitalRead(RESET_BTN) == LOW) { 
    systemReset(); 
  } 
 
  // RFID SCAN 
  if (!accessGranted && 
      rfid.PICC_IsNewCardPresent() && 
      rfid.PICC_ReadCardSerial()) { 
 
    int voterIndex = findVoter(rfid.uid.uidByte); 
 
    if (voterIndex == -1) { 
      fraudAlert("Wrong ID"); 
    } 
13 
 
    else if (voters[voterIndex].voted) { 
      fraudAlert("Already Voted"); 
    } 
    else { 
      accessGranted = true; 
      currentVoter = voterIndex; 
 
      digitalWrite(GREEN_LED, HIGH); 
      lcd.clear(); 
      lcd.print("Welcome"); 
      lcd.setCursor(0, 1); 
      lcd.print(voters[voterIndex].name); 
 
      delay(2000); 
      lcd.clear(); 
      lcd.print("Select Candidate"); 
      lcd.setCursor(0, 1); 
      lcd.print("PTI1 PML2 PPP3"); 
    } 
    rfid.PICC_HaltA(); 
  } 
 
  if (accessGranted) { 
    checkMultiplePress(); 
    checkVoteButton(BTN_C1, 0); 
    checkVoteButton(BTN_C2, 1); 
    checkVoteButton(BTN_C3, 2); 
  } 
} 
 
// ---------------- FUNCTIONS ---------------- 
 
int findVoter(byte *uid) { 
  for (int i = 0; i < TOTAL_VOTERS; i++) { 
    bool match = true; 
    for (byte j = 0; j < 4; j++) { 
      if (uid[j] != voters[i].uid[j]) { 
        match = false; 
        break; 
      } 
    } 
    if (match) return i; 
  } 
  return -1; 
} 
 
void checkMultiplePress() { 
  int count = 0; 
14 
 
  if (digitalRead(BTN_C1) == LOW) count++; 
  if (digitalRead(BTN_C2) == LOW) count++; 
  if (digitalRead(BTN_C3) == LOW) count++; 
 
  if (count > 1) fraudAlert("Multi Button"); 
} 
 
void checkVoteButton(int pin, int candidate) { 
  if (digitalRead(pin) == LOW) { 
 
    unsigned long start = millis(); 
    while (digitalRead(pin) == LOW) { 
      if (millis() - start > LONG_PRESS_TIME) { 
        fraudAlert("Long Press"); 
        return; 
      } 
    } 
    castVote(candidate); 
  } 
} 
 
void castVote(int candidate) { 
 
  voters[currentVoter].voted = true; 
  voteCount[candidate]++; 
  totalVotes++; 
 
  lcd.clear(); 
  lcd.print("Thanks for Vote"); 
  delay(2000); 
 
  if (totalVotes == TOTAL_VOTERS) { 
    showWinner(); 
  } else { 
    resetSystem(); 
  } 
} 
 
void showWinner() { 
 
  lcd.clear(); 
  lcd.print("Results Ready"); 
  delay(2000); 
 
  lcd.clear(); 
 
  if (voteCount[0] > voteCount[1] && voteCount[0] > voteCount[2]) { 
    lcd.print("Winner: PTI"); 
15 
 
  } 
  else if (voteCount[1] > voteCount[0] && voteCount[1] > voteCount[2]) { 
    lcd.print("Winner: PML"); 
  } 
  else if (voteCount[2] > voteCount[0] && voteCount[2] > voteCount[1]) { 
    lcd.print("Winner: PPP"); 
  } 
  else { 
    lcd.print("Result: TIE"); 
  } 
 
  lcd.setCursor(0, 1); 
  lcd.print("C1:"); 
  lcd.print(voteCount[0]); 
  lcd.print(" C2:"); 
  lcd.print(voteCount[1]); 
  lcd.print(" C3:"); 
  lcd.print(voteCount[2]); 
 
  digitalWrite(GREEN_LED, LOW); 
} 
 
void fraudAlert(const char* msg) { 
 
  lcd.clear(); 
  lcd.print("FRAUD ALERT"); 
  lcd.setCursor(0, 1); 
  lcd.print(msg); 
 
  digitalWrite(RED_LED, HIGH); 
  digitalWrite(BUZZER, HIGH); 
 
  delay(3000); 
 
  digitalWrite(RED_LED, LOW); 
  digitalWrite(BUZZER, LOW); 
 
  resetSystem(); 
} 
 
void resetSystem() { 
  accessGranted = false; 
  currentVoter = -1; 
  digitalWrite(GREEN_LED, LOW); 
  showScanMessage(); 
} 
 
void systemReset() { 
for (int i = 0; i < TOTAL_VOTERS; i++) { 
voters[i].voted = false; 
} 
voteCount[0] = voteCount[1] = voteCount[2] = 0; 
totalVotes = 0; 
digitalWrite(GREEN_LED, LOW); 
digitalWrite(RED_LED, LOW); 
digitalWrite(BUZZER, LOW); 
lcd.clear(); 
lcd.print("SYSTEM RESET"); 
delay(2000); 
showScanMessage(); 
} 
void showScanMessage() { 
lcd.clear(); 
lcd.print("Scan ID Card"); 
} 
