<p align="center">
  <img src="banner electronic voting machin e.png" alt="Electronic Voting Machine with Fraud Detection" width="100%">
</p>
\# 
Electronic Voting Machine with Fraud Detection



A hardware-based Electronic Voting Machine developed as a Digital Logic Design project using Arduino and RFID technology.



The system is designed to authenticate voters, record votes, and detect multiple types of suspicious or unauthorized voting attempts.



\## Features



\- RFID-based voter authentication

\- Unauthorized RFID detection

\- Duplicate voting detection

\- Multiple-button press detection

\- Long-press detection

\- Vote counting

\- Candidate selection

\- Winner/result calculation

\- LCD-based instructions and feedback

\- Red LED and buzzer fraud alerts

\- Green LED for successful voter authentication

\- System reset functionality



\## Fraud Detection



The system detects several potentially fraudulent actions:



\### 1. Invalid RFID Card

If an unregistered RFID card is scanned, the system displays a fraud alert.



\### 2. Duplicate Voting

Once a voter has successfully cast a vote, their RFID is marked as having voted. If the same card is scanned again, the system detects the attempt and triggers a fraud alert.



\### 3. Multiple Button Press

If more than one candidate button is pressed simultaneously, the system identifies it as suspicious activity.



\### 4. Long Button Press

Holding a candidate button for longer than the defined limit triggers a fraud alert.



When suspicious activity is detected, the system activates the red LED and buzzer and displays the corresponding warning on the LCD.



\## Hardware Components



\- Arduino

\- MFRC522 RFID Reader

\- RFID Cards/Tags

\- 16x2 LCD

\- Push Buttons

\- Green LED

\- Red LED

\- Buzzer

\- Jumper Wires

\- Breadboard



\## Technologies Used



\- Arduino

\- C/C++

\- RFID

\- SPI Communication

\- Digital Logic Design



\## System Workflow



```text

RFID Card Scanned

&#x20;       ↓

Voter Authentication

&#x20;       ↓

Is the RFID Valid?

&#x20;  ↙            ↘

&#x20;No              Yes

&#x20;↓                ↓

Fraud Alert    Already Voted?

&#x20;                ↙       ↘

&#x20;              Yes        No

&#x20;               ↓          ↓

&#x20;         Fraud Alert   Vote Access

&#x20;                           ↓

&#x20;                   Candidate Selection

&#x20;                           ↓

&#x20;                      Vote Recorded

&#x20;                           ↓

&#x20;                    Voter Marked Voted

&#x20;                           ↓

&#x20;                     Results / Winner


## Project Objective

The objective of this project is to demonstrate how digital logic concepts can be applied to a practical electronic voting system while incorporating basic mechanisms for voter authentication and fraud detection.

## Project Structure

```text
Electronic-Voting-Machine-Fraud-Detection/
│
├── electronic_voting_machine.ino
├── README.md
└── .gitattributes

