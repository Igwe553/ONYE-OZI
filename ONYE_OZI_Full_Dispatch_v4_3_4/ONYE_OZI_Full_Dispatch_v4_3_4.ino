/*
 v4.3.4: ordinary 101 -> bounded low-speed straight travel in mission direction.
 000 -> existing expanded search; directional tape -> ordinary steering.
 Persistent 101 -> motors off, mission-retaining HOLD (not cancellation).
 Tested special bypass entry/rejoin actions remain unchanged.
 Header notes below describe historical versions where applicable.
*/
/*
 v4.3.4: timed expanded local line search.
 Both pivots at nominal original position; rearward 40 mm; both pivots;
 forward 80 mm; both pivots; rearward 40 mm then Line missing if no tape.
 Chassis directions are absolute: rearward always uses REV pins in either mission.
 All distances and angles are UNCALIBRATED timed estimates; encoders unused.
 New routine below supersedes historical search notes retained in older header.
*/
/*
 v4.3.4 EXPERIMENTAL LINE SEARCH - NOT THE v4.2 DISSERTATION TRIAL BASELINE.
 000 during departure, ordinary tracking, entry or rejoin starts a bounded search.
 First pivot: right wheel UNPOWERED; left forward CW ~60 deg, left reverse
 CCW ~130 deg, left forward CW ~70 deg if no valid line has been found.
 If still no line, swap wheels: left UNPOWERED; right reverse CW ~60 deg,
 right forward CCW ~130 deg, right reverse CW ~70 deg.
 Durations are uncalibrated starting values. Encoders are NOT read.
 This only attempts to restore heading, never guarantees original position.
 Five valid tracking patterns require 3 equal stationary samples.
 Search readings NEVER count navigation/workstation bars.
 At most 3 searches per travel leg; no unbounded blind driving on 000.
 Search aborts to fault for a detected front/rear obstacle <=20 cm.
 Side clearance is NOT measured. Test on a wide, clear, level platform.
 All original pin allocations, masks, dwell, controls and Wi-Fi remain.
*/
/*
 ONYE-OZI v4.3.4 — commissioning and dissertation trial records

 Wi-Fi: ONYE-OZI | password: 05112026 | http://192.168.4.1
 After uploading, forget/rejoin the Wi-Fi network with the new password.
 No GPIO wiring or motor PWM settings were changed. Encoders remain unused.

 IMPORTANT SENSOR CHECK (motor power disconnected):
 Bare running surface under all heads => 000.
 Tape under left only => 100; centre only => 010; right only => 001.
 Broad black target under all three => 111. Test front AND rear arrays.
 Calibrate sensitivity over the actual aluminium running surface at the fitted
 sensor height. A false 110 over centred tape causes a real left correction.
 Do not hide a defective sensor by changing the tape truth table.

 Bypass acquisition: three consecutive centre-present 010/110/011 samples.
 100 and 001 remain accepted steering readings, but cannot declare acquisition.
 101 remains a bounded overlap, NOT a station. 000 starts a bounded timed line search.
 Navigation-marker re-arming still requires three 010 readings to avoid counting
 a wide junction more than once. Initial centred-tape calibration is essential.
 Acquisition limits: 3 s. Navigation: 25 s. Travel stage: 45 s.
 Unloading: 15 s per selected station. Departure delay: 1.5 s.
 Counter-rotation pulse maximum remains 200 ms with drivers-off changeovers.

 All seven routes are supported. Deliveries are served in physical ascending
 order, followed by reverse return. Mask 1=WS1, 2=WS2, 3=WS1+WS2, 4=WS3,
 5=WS1+WS3, 6=WS2+WS3, 7=WS1+WS2+WS3.
 Static obstruction at the entrance decision point selects the marked bypass.
 Ordinary travel obstacle <=20 cm pauses; >=30 cm for 2 s permits resumption.
 No echo is unknown, not a detected obstacle. Ordinary supervised tracking can
 continue on timeout; entrance routing still requires supporting range votes.
 The sensors do NOT classify an object as static or dynamic.

 STOP/S holds the mission; Resume/R checks clearance. Cancel/X discards it.
 Clear fault/C, or hold physical START >=3 s then release, only AFTER manual
 return to Store. Clear does not drive. Reset/power loss does not retain a trip.

 TRIAL WORKFLOW:
 1. At Store, choose scenario I, II, III, IV or OTHER in Trial records; enter
    measured outward payload in grams and battery-before voltage. Save.
    I requires mask 1; II mask 5; III mask 2; IV mask 4. OTHER accepts all masks.
    These entries remain for following trials until changed. Blank = unmeasured.
 2. Select the route and START. One row is allocated for each accepted dispatch.
    Trials that fault or are cancelled stay in the results. At 64 rows, new
    dispatch is refused; download first, then restart at Store for a new session.
 3. After the trip/fault, enter the trial number and physical observations:
    contact, intervention, signed stopping errors, minimum physical clearance,
    and battery-after voltage. Unmeasured values must stay blank. Re-saving the
    observation form replaces that row's manual observations, including blanks.
 4. Download trial CSV and recent log while at Store, Fault, or operator HOLD.
    Downloads are blocked during active travel/unloading/automatic obstacle wait
    to limit control-loop delays. Live text and raw sensor arrays update by Wi-Fi.
 5. DOWNLOAD BEFORE POWER-OFF/RESET/UPLOAD. Rows and recent log are RAM-only.
    Each session restarts numbering at 1; rename files with date/session names.

 DATA INTERPRETATION:
 COMPLETED = controller detected Store; it does not prove no contact, no slip,
 or accurate positioning. Decide experimental success using manual observations.
 out_commanded_ms/back_commanded_ms measure driver-enabled intervals, including
 counter-rotation. They are NOT measured wheel motion or odometry.
 out_stationary_ms/back_stationary_ms include decision sampling/changeovers and
 other motor-disabled travel-state intervals. No absolute physical position is
 inferred. Holds, clearance waiting, unloading, arming and other states are
 accumulated separately. Their sum equals the recorded total mission duration.
 All times are milliseconds since accepted START, not wall-clock date/time.
 first_out/last_station/first_reverse/Store fields record event timestamps.
 Wall outward duration = last_station - first_out (includes intermediate dwell
 and pauses); wall return duration = Store - first_reverse (includes pauses).
 Per-station arrival timestamps and unloading-state durations are included.
 Actual stopping and wheel-motion timing should be verified against video.
 min_front/rear_ultrasonic_cm are minimum valid readings during the entire
 trial, NOT ruler clearances and NOT necessarily the threshold-crossing sample.
 front_bypass/rear_bypass: -1 unvisited/undecided; 0 straight; 1 bypass.
 Contact/intervention: blank unrecorded; 0 no; 1 yes.
 Error sign: positive beyond bar centre in that direction of travel, negative
 short of it. Measure from sensing-array centreline to transverse-bar centre.
 Live log is bounded to the most recent 160 lines; older lines are overwritten.
 Trial rows survive log rollover, but neither survives power loss/reset.

 PROTOTYPE GEOMETRY (operator-measured, not encoder feedback):
 Platform 3250 x 555 mm; five aluminium plates, each 650 x 555 mm.
 Unloaded mass 2.50 kg. Earlier bench payload was 0.50 kg.
 Formal v4.2 report trials used only the approximately 1.20 kg laptop,
 retained outward and return (approximately 3.70 kg gross).
 v4.3.4 search trials must be recorded separately from those v4.2 results.
 Main line Store-to-WS1 2100, WS2 2610, WS3 3080 mm.
 Bypass Store-to-WS3 3500 mm; curved tape section 1000 mm; offset 297 mm.
 Hence bypass adds 420 mm when the same branch/rejoin is used. Expected
 Store-to-WS2 via that bypass = 3030 mm; verify physically before speed analysis.
 Tape 28 mm; transverse markers 28 x 120 mm. Line heads 6 mm above surface;
 ultrasonic sensing heads 120 mm above surface. The software does not measure
 these dimensions, actual travelled distance, mass, voltage, contact or clearance.
 This is a controlled prototype demonstration, not unrestricted navigation.
*/

/*
 ONYE-OZI v4.3.4 FULL DISPATCH WITH ENTRANCE BYPASS.
 Preserve v1.6 production dispatch and separate tested navigation sketches.
 Sequence: four entrance markers -> WS1 -> 15 s wait ->
 four entrance markers in reverse -> actual Store bar.
 WS1/WS2/WS3 and masks 1..7 enabled; ascending delivery order.
 Front entry 0/140; rear entry 45/100; acquisition of 010/110/011 <=3 s.
 Each navigation section has a 25 s limit; each travel stage has 45 s.
 Stationary range decisions classify zones: <=65 bypass, >=75 straight.
 Decisions sample 5 to 7 times: 2 blocked votes select bypass; 3 clear votes
 with no blocked/boundary votes select straight. Missing echoes do not vote.
 Unresolved/conflicting results remain faults. Clear-range spread alone is
 no longer rejected. Ordinary 101 overlaps are crossed straight for <=300 ms.
 000 starts a bounded timed line search; centred 010 is required before WS1/Store detection arms.
 During supervised travel only, no echo is unknown and permits line tracking.
 Obstacle pause retains mission; valid >=30 cm for 2 s is needed to resume.
 Each printed travel-stage time includes stationary range checks; excludes
 unloading, arming delay and explicit obstacle/operator holds. Not pure moving time.
 Phone: ONYE-OZI / 05112026, http://192.168.4.1, serial 115200.
 FAULT: after manual return to Store, hold physical START >=3 s and release to clear.
 M: WS1 dispatch; 1/2/3 direct station dispatch. Panel/phone: masks 1..7. S: retain/stop. R: resume. X: cancel. C: acknowledge manual return to Store.
 T: stationary front/rear arrays and FRONT range only. Phone shows raw arrays live.
 Reporting: 64 trial rows and last 160 log lines in RAM; download before power-off.
 Commanded-drive times are NOT measured motion; physical clearances/errors are manual.
 Motors never start automatically after reset or fault clear.
 Start at actual Store before the first navigation marker; 000 triggers bounded search.
 Nose always faces WS1; return reverses without turning the chassis around.
*/
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <math.h>
#include <stdlib.h>
#include <initializer_list>

// =============================================================
// 1. CONFIRMED HARDWARE CONNECTIONS
// =============================================================

const int BUTTON_ADC = 2;                // Veroboard M32

// Chassis left, centre, right. Black tape = 1, white = 0.
const int FRONT_LINE[] = {1, 12, 16};
const int REAR_LINE[]  = {42, 41, 40};

const int FRONT_TRIG = 9;
const int FRONT_ECHO = 13;
const int REAR_TRIG  = 19;
const int REAR_ECHO  = 20;

const int LEFT_FWD  = 4;
const int LEFT_REV  = 5;
const int RIGHT_FWD = 7;
const int RIGHT_REV = 6;
const int DRIVE_EN  = 8;

const int MOTOR_PINS[] = {LEFT_FWD, LEFT_REV, RIGHT_FWD, RIGHT_REV};

const int YELLOW_LED = 38;
const int RED_LED    = 17;
const int GREEN_LED  = 48;
const int BUZZER     = 47;               // GPIO47 -> K19

// =============================================================
// 2. SETTINGS FROM THE TESTED ROBOT
// =============================================================

const int STRAIGHT_PWM = 115;
const int SLOW_PWM     = 45;
const int FAST_PWM     = 140;

const float STOP_CM = 20.0f;

const unsigned long SAMPLE_MS          = 20;
const unsigned long PING_MS            = 70;
const unsigned long ECHO_TIMEOUT_US    = 30000;
const unsigned long LEG_LIMIT_MS       = 45000;
const unsigned long UNLOAD_MS          = 15000;
const unsigned long BAR_CLEAR_LIMIT_MS = 1000;
const unsigned long BUTTON_STABLE_MS   = 60;
const int CLEAR_SAMPLES_NEEDED         = 3;

const char* WIFI_NAME     = "ONYE-OZI";
const char* WIFI_PASSWORD = "05112026";

WebServer server(80);
bool wifiReady = false;

// =============================================================
// 3. MISSION MEMORY AND INDICATORS
// =============================================================

enum Phase { STORE, MANUAL_HOLD, PAUSED, ARMING, OUTBOUND, UNLOADING, INBOUND, FAULT };
Phase phase = STORE;
Phase beforePause=STORE;
bool pauseFront=true, pausedDeparture=false;
unsigned long pauseAt=0, clearAt=0, clearCount=0;

bool navigationComplete=false;
bool clearingNavigationExit=false;
bool exitSplitSeen=false;
unsigned long exitSplitAt=0;
int route=0, bay=0, held=0;
unsigned long pressedAt=0, armedAt=0, toneAt=0;
bool removalTone=false;
int bitWS(int ws){ return 1 << (ws-1); }
int selectedWS = 0;       // Pending choice; 0 means nothing selected.
int destination = 0;      // Destination of the mission in progress.
int barsSeen = 0;
int clearSamples = 0;
int lastDrivenPattern = -1;
bool crossingBar = false;
bool splitActive=false;
unsigned long splitAt=0;
const unsigned long SPLIT_LIMIT_MS=300;
bool overlapAllowed(int p){
  // Central Soft101 handler owns bounded ordinary overlap recovery.
  if(p!=5)splitActive=false;
  return true;
}

unsigned long legStarted = 0;
unsigned long arrived = 0;
unsigned long barEntered = 0;
unsigned long lastPing = 0;
unsigned long lastSample = 0;
unsigned long currentOutboundMs = 0;

// Only a successful return updates the last completed trip.
int completedWS = 0;
unsigned long completedOutMs = 0;
unsigned long completedBackMs = 0;

const char* faultReason = "";
bool rangeRecorded = false;
bool lastRangeFront = true;
float lastRangeCm = -1.0f;

// Physical panel decoding and debounce.
const int KEY_UNKNOWN = -1;
const int KEY_IDLE = 0;
const int KEY_START = 4;
int candidateKey = KEY_UNKNOWN;
unsigned long candidateSince = 0;
bool panelArmed = false;

bool moving() {
  return phase == OUTBOUND || phase == INBOUND;
}

const char* phaseName() {
  switch (phase) {
    case MANUAL_HOLD: return "HOLD";
    case PAUSED: return "PAUSED";
    case ARMING: return "ARMING";
    case STORE:     return "STORE";
    case OUTBOUND:  return "OUTBOUND";
    case UNLOADING: return "UNLOADING";
    case INBOUND:   return "INBOUND";
    default:        return "FAULT";
  }
}

// Reporting records commanded activity, not measured wheel motion. RAM-only.
// Download before reset/power-off. Measurements entered by the operator are not sensors.
class WirelessLog : public Print {
public:
  static const int CAP=160, WIDTH=224;
  char lines[CAP][WIDTH] = {};
  char pending[WIDTH] = {};
  uint32_t seq=0;unsigned int len=0;
  using Print::write;
  size_t write(uint8_t c) override {
    Serial.write(c);
    if(c=='\r')return 1;
    if(c=='\n'){
      ++seq;snprintf(lines[(seq-1)%CAP],WIDTH,"%lu ms | %s",millis(),pending);
      len=0;pending[0]=0;
    }else if(len<WIDTH-35){pending[len++]=char(c);pending[len]=0;}
    return 1;
  }
  String text(uint32_t after=0){
    String out;out.reserve(12000);
    uint32_t first=seq>CAP?seq-CAP+1:1;
    if(after && after+1<first)out+="[Older log lines overwritten]\n";
    if(first<=after)first=after+1;
    for(uint32_t n=first;n<=seq;n++){out+=lines[(n-1)%CAP];out+='\n';}
    return out;
  }
} Log;

class TrialRecorder {
public:
  enum Bucket {ARM,OUT_PWM,BACK_PWM,OUT_IDLE,BACK_IDLE,DWELL,WAIT,HOLD,OTHER,NBUCKET};
  struct Row {
    uint32_t id=0,started=0,total=0,ms[NBUCKET]={},dwell[3]={};
    uint32_t firstOut=0,lastOut=0,firstBack=0,storeAt=0,arrival[3]={};
    int mask=0,served=0,pauses=0,holds=0,frontBypass=-1,rearBypass=-1;
    float payload=-1,battery=-1,batteryAfter=-1,minimumFront=-1,minimumRear=-1;
    char scenario[8]={},outcome[16]={},reason[120]={};
    // Manual observations, -1 = unrecorded, 0 = no, 1 = yes.
    int contact=-1,intervention=-1;
    float wsError[3]={-9999,-9999,-9999},storeError=-9999,clearance=-1;
  } rows[64];
  int count=0;bool active=false,commanded=false;
  unsigned long at=0;Bucket bucket=OTHER;int dwellBay=0;Phase lastPhase=STORE;
  char scenario[8]="OTHER";float payload=-1,battery=-1;
  Row* latest(){return count?&rows[count-1]:nullptr;}
  Bucket classify(){
    if(phase==ARMING)return ARM;
    if(phase==MANUAL_HOLD)return HOLD;
    if(phase==PAUSED)return WAIT;
    if(phase==UNLOADING)return DWELL;
    if(phase==OUTBOUND)return commanded?OUT_PWM:OUT_IDLE;
    if(phase==INBOUND)return commanded?BACK_PWM:BACK_IDLE;
    return OTHER;
  }
  void tick(){
    unsigned long now=millis();
    if(active){
      Row &r=*latest();unsigned long dt=now-at;r.ms[bucket]+=dt;r.total=now-r.started;
      if(bucket==DWELL && dwellBay>=1 && dwellBay<=3)r.dwell[dwellBay-1]+=dt;
      if(phase!=lastPhase){if(phase==PAUSED)++r.pauses;if(phase==MANUAL_HOLD)++r.holds;}
    }
    at=now;bucket=classify();dwellBay=bay;lastPhase=phase;
  }
  bool begin(int mask){
    if(count>=64)return false;
    tick();Row &r=rows[count++];r=Row();r.id=count;r.mask=mask;r.started=millis();
    r.payload=payload;r.battery=battery;snprintf(r.scenario,sizeof(r.scenario),"%s",scenario);
    snprintf(r.outcome,sizeof(r.outcome),"ACTIVE");active=true;at=r.started;tick();return true;
  }
  void finish(const char* outcome,const char* reason){
    if(!active)return;tick();Row &r=*latest();
    snprintf(r.outcome,sizeof(r.outcome),"%s",outcome);
    snprintf(r.reason,sizeof(r.reason),"%s",reason);active=false;
  }
  void range(bool front,float cm){
    if(!active || cm<0)return;
    float &m=front?latest()->minimumFront:latest()->minimumRear;
    if(m<0 || cm<m)m=cm;
  }
  String quote(const char* t){String o="\"";for(;*t;t++){if(*t=='\"')o+='\"';if(*t!='\r'&&*t!='\n')o+=*t;}return o+'\"';}
  String csv(){
    tick();String o;o.reserve(24000);
    o="firmware,trial,scenario,route_mask,outcome,payload_g_manual,battery_V_manual,total_ms,arming_ms,out_commanded_ms,back_commanded_ms,out_stationary_ms,back_stationary_ms,unloading_ms,clearance_wait_ms,operator_hold_ms,other_ms,WS1_dwell_ms,WS2_dwell_ms,WS3_dwell_ms,served_mask,obstacle_pauses,operator_holds,front_bypass,rear_bypass,min_front_ultrasonic_cm,min_rear_ultrasonic_cm,contact_manual,intervention_manual,WS1_error_mm_manual,WS2_error_mm_manual,WS3_error_mm_manual,Store_error_mm_manual,min_physical_clearance_mm_manual,battery_after_V_manual,first_out_from_START_ms,last_station_from_START_ms,first_reverse_from_START_ms,Store_from_START_ms,WS1_arrival_from_START_ms,WS2_arrival_from_START_ms,WS3_arrival_from_START_ms,reason\r\n";
    for(int n=0;n<count;n++){
      Row &r=rows[n];o+="4.3.4,";o+=String(r.id)+","+r.scenario+","+String(r.mask)+","+r.outcome+",";
      if(r.payload>=0)o+=String(r.payload,1);o+=',';if(r.battery>=0)o+=String(r.battery,2);
      o+=',';o+=String(r.total);
      for(int i=0;i<NBUCKET;i++)o+=","+String(r.ms[i]);
      for(int i=0;i<3;i++)o+=","+String(r.dwell[i]);
      o+=","+String(r.served)+","+String(r.pauses)+","+String(r.holds);
      o+=","+String(r.frontBypass)+","+String(r.rearBypass);
      o+=',';if(r.minimumFront>=0)o+=String(r.minimumFront,1);
      o+=',';if(r.minimumRear>=0)o+=String(r.minimumRear,1);
      o+=',';if(r.contact>=0)o+=String(r.contact);
      o+=',';if(r.intervention>=0)o+=String(r.intervention);
      for(int i=0;i<3;i++){o+=',';if(r.wsError[i]!=-9999)o+=String(r.wsError[i],1);}
      o+=',';if(r.storeError!=-9999)o+=String(r.storeError,1);
      o+=',';if(r.clearance>=0)o+=String(r.clearance,1);
      o+=',';if(r.batteryAfter>=0)o+=String(r.batteryAfter,2);
      for(uint32_t t:{r.firstOut,r.lastOut,r.firstBack,r.storeAt}){o+=',';if(t)o+=String(t);}
      for(int i=0;i<3;i++){o+=',';if(r.arrival[i])o+=String(r.arrival[i]);}
      o+=',';o+=quote(r.reason);o+="\r\n";
    }return o;
  }
} Trials;

void setDrivePower(bool enabled){
  Trials.tick();Trials.commanded=enabled;
  if(enabled && Trials.active){
    auto &r=*Trials.latest();unsigned long elapsed=millis()-r.started;
    if(phase==OUTBOUND && !r.firstOut)r.firstOut=elapsed;
    if(phase==INBOUND && !r.firstBack)r.firstBack=elapsed;
  }
  digitalWrite(DRIVE_EN,enabled?HIGH:LOW);Trials.tick();
}

// Exit a special turn only with centre tape present. 100/001 remain valid
// correction patterns, but are not evidence that a junction has been acquired.
bool acquiredLine(int p){return p==0b010 || p==0b110 || p==0b011;}


void setIndicators() {
  Trials.tick();
  digitalWrite(YELLOW_LED, phase == STORE || phase == ARMING);
  digitalWrite(RED_LED, moving());
  digitalWrite(GREEN_LED, phase == UNLOADING);
}

void motorsOff() {
  // Disable both drivers first, then clear their four PWM channels.
  setDrivePower(false);
  for (int pin : MOTOR_PINS) analogWrite(pin, 0);
  lastDrivenPattern = -1;
}

void clearSelection() {
  held=0; removalTone=false; digitalWrite(BUZZER,LOW);
  selectedWS = 0;
  panelArmed = false;     // A held button must be released first.
  candidateKey = KEY_UNKNOWN;
  candidateSince = millis();
}

namespace Recovery { void abort(); }

void stopFault(const char* why) {
  Recovery::abort();
  motorsOff();
  digitalWrite(BUZZER, LOW);

  // Preserve the original reason if STOP is pressed after another fault.
  if (phase == FAULT) return;

  Trials.finish(String(why).startsWith("Operator cancelled")?"CANCELLED":"FAULT",why);
  faultReason = why;
  phase = FAULT;
  clearSelection();
  setIndicators();

  Log.print("STOP: ");
  Log.println(why);
  Log.println("Return robot to store manually. Use phone Clear fault or serial C.");
}

// The phone and Serial Monitor both use this function.
// Clearing is an acknowledgement only. It NEVER calls dispatch().
void clearFaultAtStore(const char* source) {
  if (phase != FAULT) {
    Log.printf("%s CLEAR ignored: no fault to clear.\n", source);
    return;
  }

  motorsOff();
  digitalWrite(BUZZER, LOW);
  clearSelection();

  destination = 0;
  barsSeen = 0;
  clearSamples = 0;
  crossingBar = false;
  faultReason = "";
  phase = STORE;
  setIndicators();

  Log.printf("%s CLEAR: fault cleared. Ready at store.\n", source);
}

// =============================================================
// 4. LINE SENSORS AND MOTOR COMMANDS
// =============================================================

int readLine(bool front) {
  const int* p = front ? FRONT_LINE : REAR_LINE;
  return (digitalRead(p[0]) << 2) |
         (digitalRead(p[1]) << 1) |
          digitalRead(p[2]);
}

void printBits(int p) {
  Log.printf("%d%d%d", (p >> 2) & 1, (p >> 1) & 1, p & 1);
}

// 101 is split black: cross briefly straight; it is never counted as a bar.
bool wheelSpeeds(int pattern, int &left, int &right) {
  switch (pattern) {
    case 0b101:
      left = 85; right = 85; return true;
    case 0b010:
      left = STRAIGHT_PWM; right = STRAIGHT_PWM; return true;
    case 0b100:
    case 0b110:
      left = SLOW_PWM; right = FAST_PWM; return true;
    case 0b001:
    case 0b011:
      left = FAST_PWM; right = SLOW_PWM; return true;
    default:
      left = 0; right = 0; return false;
  }
}

void drive(bool front, int pattern, int left, int right) {
  if (pattern == lastDrivenPattern) return;

  // Opposite-direction pins were cleared before this leg began.
  analogWrite(front ? LEFT_FWD : LEFT_REV, left);
  analogWrite(front ? RIGHT_FWD : RIGHT_REV, right);
  setDrivePower(true);
  lastDrivenPattern = pattern;

  Log.print("DRIVE | line ");
  printBits(pattern);
  Log.printf(" | LEFT PWM %d | RIGHT PWM %d\n", left, right);
}

// =============================================================
// 5. ULTRASONIC CHECKS
// =============================================================

float measureRange(bool front) {
  int trig = front ? FRONT_TRIG : REAR_TRIG;
  int echo = front ? FRONT_ECHO : REAR_ECHO;

  digitalWrite(trig, LOW);  delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);

  unsigned long us = pulseIn(echo, HIGH, ECHO_TIMEOUT_US);
  float cm=us == 0 ? -1.0f : us * 0.01715f;
  Trials.range(front,cm);return cm;
}

bool pathClear(bool front, bool announce) {
  float cm = measureRange(front);
  rangeRecorded = true;
  lastRangeFront = front;
  lastRangeCm = cm;

  // Unknown range pauses the mission without clearing its route.
  if (cm < 0) {
    // Supervised open-track mode: timeout is unknown, not a measured clearance.
    if (announce) Log.println("No echo: open-track mode; range unknown.");
    return true;
  }
  if (cm <= STOP_CM) {
    motorsOff();
    beforePause=phase; pausedDeparture=announce; pauseFront=front;
    phase=PAUSED; pauseAt=lastPing=millis(); clearCount=0;
    digitalWrite(BUZZER,LOW); setIndicators();
    Log.println(cm<0 ? "PAUSED: no echo; waiting for a valid clear range." : "PAUSED: obstacle. Automatic restart enabled.");
    if(cm>=0) Log.printf("Distance: %.1f cm\n", cm);
    return false;
  }

  if (announce) {
    Log.printf("%s range %.1f cm: clear.\n",
                  front ? "FRONT" : "REAR", cm);
  }
  return true;
}

// =============================================================
// 6. MISSION SELECTION, START, ARRIVAL AND RETURN
// =============================================================

namespace Entrance {
const int FRONT_LINE[]={1,12,16}, REAR_LINE[]={42,41,40};
const int MOTOR_PINS[]={4,5,7,6};
const int DRIVE_EN=8, FRONT_TRIG=9, FRONT_ECHO=13;
const int REAR_TRIG=19, REAR_ECHO=20;
const int YELLOW=38, RED=17, GREEN=48, BUZZER=47;
const int PWM=115;
const int SLOW_PWM=45, FAST_PWM=140;
const unsigned long JUNCTION_STRAIGHT_MS=350;
bool straightGate=false;
enum RejoinState { REJOIN_IDLE, REJOIN_CHANGEOVER, REJOIN_PULSE, REJOIN_FORWARD_WAIT };
RejoinState rejoinState=REJOIN_IDLE;
bool rejoinUsed=false, rejoinDone=false, rejoinAcquiring=false;
bool pulseNeedsRestore=false;
int rejoinCentred=0;
unsigned long rejoinAt=0, rejoinPulseAt=0, rejoinBegan=0;
const unsigned long REJOIN_PULSE_MS=200, CHANGEOVER_MS=10, REJOIN_LIMIT_MS=3000;

void outputsOff(){
  setDrivePower(false);
  for(int p:MOTOR_PINS)analogWrite(p,0);
}
bool takeBypass=false, turningLeft=false, decisionMade=false;
bool decisionPending=false;
int decisionAttempts=0, nearVotes=0, clearVotes=0, boundaryVotes=0;
float nearTotal=0, clearTotal=0;
unsigned long decisionSampleAt=0;
const unsigned long DECISION_SAMPLE_MS=100;
int turnCentred=0;
unsigned long turnStarted=0;
const unsigned long TURN_MIN_MS=350, TURN_LIMIT_MS=3000;
unsigned long gateStarted=0;
int lastLeft=-1,lastRight=-1;
const unsigned long LIMIT_MS=25000, SAMPLE_MS=20, PING_MS=100;

bool running=false, blackEpisode=false;
bool frontMode=true;
int events=0, clearSamples=0, previous=-1;
unsigned long started=0,lastSample=0,lastPing=0;
const char* statusText="Ready: forward route-selection test";
float lastCm=-1;

void motorCommand(int left,int right){
  analogWrite(frontMode?5:4,0);analogWrite(frontMode?6:7,0);
  analogWrite(frontMode?4:5,left);analogWrite(frontMode?7:6,right);
  setDrivePower(true);
  if(left!=lastLeft || right!=lastRight){
    Log.printf("%s PWM LEFT %d | RIGHT %d\n",frontMode?"FORWARD":"REVERSE",left,right);
    lastLeft=left;lastRight=right;
  }
}

int line(bool front){
  const int* p=front?FRONT_LINE:REAR_LINE;
  return (digitalRead(p[0])<<2)|(digitalRead(p[1])<<1)|digitalRead(p[2]);
}
void bits(int p){Log.printf("%d%d%d",(p>>2)&1,(p>>1)&1,p&1);}
void stopTest(const char* why){
  setDrivePower(false);
  for(int p:MOTOR_PINS)analogWrite(p,0);
  running=false;statusText=why;
  straightGate=false;lastLeft=lastRight=-1;
  turningLeft=false;rejoinState=REJOIN_IDLE;rejoinAcquiring=false;
  pulseNeedsRestore=false;
  decisionPending=false;
  digitalWrite(RED,LOW);digitalWrite(YELLOW,HIGH);
  Log.print("STOP: ");Log.println(why);
}
float range(bool front){
  int t=front?FRONT_TRIG:REAR_TRIG,e=front?FRONT_ECHO:REAR_ECHO;
  digitalWrite(t,LOW);delayMicroseconds(2);
  digitalWrite(t,HIGH);delayMicroseconds(10);digitalWrite(t,LOW);
  unsigned long us=pulseIn(e,HIGH,30000);
  float cm=us?us*0.01715f:-1;Trials.range(front,cm);return cm;
}
bool clearForTest(){
  lastCm=range(frontMode);
  // Supervised open-space mode: timeout is unknown, not proof of clearance.
  if(lastCm<0)return true;
  if(lastCm<=20){
    // Preserve the current junction stage for the outer mission's obstacle pause.
    outputsOff();running=false;statusText="Obstacle within 20 cm";
    lastLeft=lastRight=-1;
    return false;
  }
  return true;
}
bool chooseRoute(){
  // Begin nonblocking, stationary sampling. Main loop still handles phone/STOP.
  outputsOff();
  decisionPending=true;decisionMade=false;
  decisionAttempts=nearVotes=clearVotes=boundaryVotes=0;
  nearTotal=clearTotal=0;
  decisionSampleAt=millis()-DECISION_SAMPLE_MS;
  statusText="Sampling main path; motors off";
  return false;
}
void updateDecision(){
  unsigned long now=millis();
  if(now-decisionSampleAt<DECISION_SAMPLE_MS)return;
  decisionSampleAt=now;
  float cm=range(frontMode);lastCm=cm;++decisionAttempts;
  Log.printf("%s decision sample %d: %.1f cm\n",
                frontMode?"FRONT":"REAR",decisionAttempts,cm);
  if(cm>=0 && cm<=20){
    stopTest("Decision obstacle within 20 cm");return;
  }
  if(cm>20 && cm<=65){++nearVotes;nearTotal+=cm;}
  else if(cm>=75){++clearVotes;clearTotal+=cm;}
  else if(cm>=0)++boundaryVotes;
  // No echo contributes no vote. Observe at least five samples.
  if(decisionAttempts<5)return;
  bool blocked=nearVotes>=2;
  bool clear=clearVotes>=3 && nearVotes==0 && boundaryVotes==0;
  Log.printf("Decision votes: blocked %d | clear %d | boundary %d | attempts %d\n",
                nearVotes,clearVotes,boundaryVotes,decisionAttempts);
  if(blocked || clear){
    takeBypass=blocked;decisionMade=true;decisionPending=false;
    if(Trials.active){if(frontMode)Trials.latest()->frontBypass=blocked?1:0;else Trials.latest()->rearBypass=blocked?1:0;}
    lastCm=blocked?nearTotal/nearVotes:clearTotal/clearVotes;
    statusText=blocked?"LEFT bypass selected":"STRAIGHT main route selected";
    Log.printf("DECISION: %s | supporting-range mean %.1f cm\n",
                  statusText,lastCm);
    lastPing=millis();lastSample=millis()-SAMPLE_MS;
    return;
  }
  if(decisionAttempts>=7)
    stopTest("Decision unknown or conflicting after retry; inspect before restarting");
}
void tick(){
  if(!running)return;
  unsigned long now=millis();
  if(now-started>=LIMIT_MS){stopTest("25-second navigation limit");return;}
  // Check pulse expiry before a potentially blocking ultrasonic measurement.
  if(rejoinState==REJOIN_PULSE && now-rejoinPulseAt>=REJOIN_PULSE_MS){
    outputsOff();rejoinState=REJOIN_FORWARD_WAIT;rejoinAt=now;
    Log.println("REJOIN: reverse pulse ended; changeover to forward.");
  }
  if(decisionPending){updateDecision();return;}
  if(now-lastPing>=PING_MS){
    lastPing=now;if(!clearForTest())return;
    now=millis();
    if(now-started>=LIMIT_MS){stopTest("25-second navigation limit");return;}
  }
  if(now-lastSample<SAMPLE_MS)return;
  lastSample=now;
  int p=line(frontMode);
  if(p!=previous){
    Log.print(frontMode?"FRONT ":"REAR ");bits(p);Log.printf(" | elapsed %lu ms\n",now-started);
    previous=p;
  }
  bool bypassRejoin=takeBypass && events==3 && !rejoinDone;
  bool straightJunction=straightGate && events==2 && !takeBypass;
  if(p==0){
    // Outer dispatch tick starts the shared search on the next loop.
    outputsOff();return;
  }
  // Tested entry/rejoin actions keep their own acquisition deadlines.
  if(turningLeft || bypassRejoin || rejoinState!=REJOIN_IDLE)splitActive=false;
  else if(!overlapAllowed(p)){stopTest("101 overlap exceeded 300 ms");return;}
  if(pulseNeedsRestore){
    pulseNeedsRestore=false;
    if(rejoinState==REJOIN_PULSE){
      // Only restore a suspended pulse AFTER current range and tape checks.
      analogWrite(frontMode?4:5,0);analogWrite(frontMode?6:7,0);
      analogWrite(frontMode?5:4,70);analogWrite(frontMode?7:6,100);
      setDrivePower(true);
    }
  }
  // Only after crossing 3 on the bypass, while tape is still visible,
  // may a left-side/straddling reading request ONE counter-rotation pulse.
  if(bypassRejoin && !rejoinUsed && (p==4 || p==6 || p==5)){
    rejoinUsed=true;rejoinAcquiring=true;rejoinCentred=0;
    rejoinState=REJOIN_CHANGEOVER;rejoinAt=rejoinBegan=now;
    outputsOff();
    Log.println("REJOIN: one counter-rotation requested; drivers off for changeover.");
  }
  if(rejoinAcquiring && now-rejoinBegan>=REJOIN_LIMIT_MS){
    stopTest("Rejoin did not acquire 010/110/011 within 3 s");return;
  }
  if(rejoinState==REJOIN_CHANGEOVER){
    if(now-rejoinAt>=CHANGEOVER_MS){
      // Forward and reverse PWM of each driver must never be active together.
      analogWrite(frontMode?4:5,0);analogWrite(frontMode?6:7,0);
      analogWrite(frontMode?5:4,70);analogWrite(frontMode?7:6,100);
      setDrivePower(true);
      rejoinState=REJOIN_PULSE;rejoinPulseAt=now;
      lastLeft=lastRight=-1;
      Log.println(frontMode?"REJOIN: LEFT reverse 70 | RIGHT forward 100":"REJOIN: LEFT forward 70 | RIGHT reverse 100");
    }
    return;
  }
  if(rejoinState==REJOIN_PULSE){
    if(p==2)++rejoinCentred;else rejoinCentred=0;
    if(now-rejoinPulseAt>=REJOIN_PULSE_MS || rejoinCentred>=3){
      outputsOff();rejoinState=REJOIN_FORWARD_WAIT;rejoinAt=now;
      Log.println("REJOIN: reverse pulse ended; changeover to forward.");
    }
    return;
  }
  if(rejoinState==REJOIN_FORWARD_WAIT){
    if(now-rejoinAt<CHANGEOVER_MS)return;
    rejoinState=REJOIN_IDLE;rejoinCentred=0;
    Log.println("REJOIN: travel-direction line tracking restored.");
  }
  if(rejoinAcquiring){
    if(acquiredLine(p))++rejoinCentred;else rejoinCentred=0;
    if(rejoinCentred>=3){
      rejoinAcquiring=false;rejoinDone=true;
      Log.println("REJOIN: centred tape acquired.");
    }
  }
  if(rejoinDone)bypassRejoin=false;
  if(turningLeft){
    if(now-turnStarted>=TURN_LIMIT_MS){
      stopTest("Bypass entry: centre-present tape (010/110/011) not acquired within 3 s");return;
    }
    if(now-turnStarted>=TURN_MIN_MS && acquiredLine(p))++turnCentred;
    else turnCentred=0;
    if(turnCentred>=3){
      turningLeft=false;blackEpisode=false;clearSamples=0;
      Log.println("BYPASS: centre-present line acquired; ordinary tracking resumed.");
      int l=PWM,r=PWM;
      if(p==6){l=SLOW_PWM;r=FAST_PWM;}else if(p==3){l=FAST_PWM;r=SLOW_PWM;}
      motorCommand(l,r);
    }else motorCommand(frontMode?0:45, frontMode?140:100);
    return;
  }
  if(p==7){
    clearSamples=0;
    if(!blackEpisode){
      blackEpisode=true;++events;
      Log.printf("Candidate black episode %d of 4\n",events);
      if(events==1){
        if(!chooseRoute())return;
        now=millis();
      }
      if(events==2 && takeBypass){
        turningLeft=true;turnStarted=now;turnCentred=0;
        Log.println(frontMode?"BYPASS entry: left 0 | right 140":"BYPASS reverse entry: left 45 | right 100");
        motorCommand(frontMode?0:45, frontMode?140:100);return;
      }
      if(events==2 && !takeBypass){
        straightGate=true;gateStarted=now;
        Log.printf("Junction %d: one straight-through interval.\n",events-1);
      }
      if(events==4){
        stopTest("Fourth episode: confirm physically at exit marker");
        return;
      }
    }
  } else {
    // Require three successive 010 samples before counting another episode.
    // This prevents 111 -> 110 -> 111 within a junction being double-counted.
    if(p==2){
      if(++clearSamples>=3)blackEpisode=false;
    } else clearSamples=0;
  }
  // Expire the short junction gate without blocking STOP, sonar or line checks.
  if(straightGate && now-gateStarted>=JUNCTION_STRAIGHT_MS){
    straightGate=false;
    Log.println("Junction gate ended: normal steering restored.");
  }
  // Only the NEW black episode handler above can start a gate.
  // Once expired, 011/110 readings receive normal steering corrections.
  int left=PWM,right=PWM;
  if(!straightGate && p!=7){
    if(bypassRejoin && (p==4 || p==6 || p==5)){left=0;right=FAST_PWM;}
    else if(p==4 || p==6){left=SLOW_PWM;right=FAST_PWM;}
    else if(p==1 || p==3){left=FAST_PWM;right=SLOW_PWM;}
  }
  motorCommand(left,right);
}

void begin(bool front){
  outputsOff();frontMode=front;splitActive=false;
  running=true;blackEpisode=false;events=clearSamples=0;previous=-1;
  decisionPending=false;
  straightGate=takeBypass=turningLeft=decisionMade=false;turnCentred=0;
  rejoinState=REJOIN_IDLE;rejoinUsed=rejoinDone=rejoinAcquiring=false;
  pulseNeedsRestore=false;
  rejoinCentred=0;lastLeft=lastRight=-1;
  started=lastPing=lastSample=millis();
  statusText="Approaching entrance-section decision marker";
}
void resumeAfterHold(unsigned long heldMs){
  started+=heldMs;gateStarted+=heldMs;turnStarted+=heldMs;
  decisionSampleAt+=heldMs;
  rejoinAt+=heldMs;rejoinPulseAt+=heldMs;rejoinBegan+=heldMs;
  // Restart any suspended direction-change sequence with outputs off.
  // A suspended pulse retains its remaining duration.
  running=true;lastSample=millis()-SAMPLE_MS;lastPing=millis()-PING_MS;
  if(rejoinState==REJOIN_PULSE){
    pulseNeedsRestore=true;
  }
}
}



namespace Recovery {
const int SEARCH_PWM=85, TRANSLATE_PWM=85;
const unsigned long CW_MS_PER_DEG=10, CCW_MS_PER_DEG=10;
// Starting estimate 0.10 m/s at TRANSLATE_PWM; calibrate both directions.
const unsigned long REVERSE_40_MS=400, FORWARD_80_MS=800;
const unsigned long DEAD_MS=20, CHECK_MS=20, MAX_TOTAL_MS=60000;
const int MAX_ATTEMPTS_PER_LEG=3;
bool active=false,front=true,powering=false,confirming=false,handoff=false;
int action=0,good=0,attempts=0,handoffGood=0;
unsigned long began=0,lastTick=0,onMs=0,offAt=0,checkAt=0,pingAt=0,excludedMs=0,handoffAt=0;
const char* status="Idle";
void abort();
void settleContext(unsigned long elapsed);
void fail(const char* why);
bool obstacleCheck();
void tick();
int positionIndex(){return action<6?0:action<13?1:2;}
bool translating(){return action==6 || action==13 || action==20;}
int rotationIndex(){return action<6?action:action<13?action-7:action-14;}
unsigned long duration(){
 if(action==6 || action==20)return REVERSE_40_MS;
 if(action==13)return FORWARD_80_MS;
 int k=rotationIndex()%3;
 return k==0?60*CW_MS_PER_DEG:k==1?130*CCW_MS_PER_DEG:70*CW_MS_PER_DEG;
}
void command(){
 // Called only after a stopped changeover, or restoring the same command.
 if(translating()){
  analogWrite(action==13?LEFT_FWD:LEFT_REV,TRANSLATE_PWM);
  analogWrite(action==13?RIGHT_FWD:RIGHT_REV,TRANSLATE_PWM);
 }else{
  int k=rotationIndex();bool ccw=k%3==1;
  int pin=k<3?(ccw?LEFT_REV:LEFT_FWD):(ccw?RIGHT_FWD:RIGHT_REV);
  analogWrite(pin,SEARCH_PWM);
 }
 setDrivePower(true);powering=true;lastTick=millis();
}
void stopped(){motorsOff();powering=false;offAt=millis();}
void announce(){
 if(translating()){
  status=action==13?"Search: forward nominal 80 mm":"Search: rearward nominal 40 mm";
  Log.printf("SEARCH action %d/21: %s (timed estimate).\n",action+1,status);
 }else{
  status=rotationIndex()<3?"Search: right wheel unpowered":"Search: left wheel unpowered";
  Log.printf("SEARCH %s position %d, action %d/21: %s; %s, nominal %d deg.\n",
   front?"FRONT":"REAR",positionIndex()+1,action+1,status,
   rotationIndex()%3==1?"CCW":"CW",rotationIndex()%3==0?60:rotationIndex()%3==1?130:70);
 }
}
void abort(){if(active)motorsOff();active=powering=confirming=false;status="Idle";}
void resetLeg(){abort();attempts=0;excludedMs=0;handoff=false;}
void settleContext(unsigned long elapsed){
 excludedMs+=elapsed;if(handoff)handoffAt+=elapsed;lastDrivenPattern=-1;splitActive=false;clearSamples=0;
 if(crossingBar)barEntered+=elapsed;
 if(exitSplitSeen)exitSplitAt+=elapsed;
 if(!navigationComplete){
  Entrance::started+=elapsed;Entrance::gateStarted+=elapsed;
  Entrance::turnStarted+=elapsed;Entrance::rejoinAt+=elapsed;
  Entrance::rejoinPulseAt+=elapsed;Entrance::rejoinBegan+=elapsed;
  Entrance::rejoinState=Entrance::REJOIN_IDLE;Entrance::pulseNeedsRestore=false;
  Entrance::lastLeft=Entrance::lastRight=-1;
  Entrance::lastSample=millis()-Entrance::SAMPLE_MS;Entrance::lastPing=millis();
 }
 lastSample=millis()-SAMPLE_MS;lastPing=millis();
}
void fail(const char* why){stopped();active=false;stopFault(why);}
bool obstacleCheck(){
 float f=measureRange(true),r=measureRange(false);
 lastRangeFront=front;lastRangeCm=front?f:r;rangeRecorded=true;
 if((f>=0&&f<=STOP_CM)||(r>=0&&r<=STOP_CM)){
  fail("Search blocked by obstacle; inspect robot.");return false;
 }
 return true;
}
bool begin(bool f){
 motorsOff();if(active)return true;
 if(++attempts>MAX_ATTEMPTS_PER_LEG){stopFault("Repeated line loss: search limit reached.");return false;}
 front=f;active=true;powering=confirming=false;action=good=0;onMs=0;
 began=offAt=lastTick=millis();checkAt=millis()-CHECK_MS;pingAt=millis()-PING_MS;
 handoff=false;announce();return true;
}
void recovered(int p){
 stopped();active=false;confirming=false;settleContext(millis()-began);
 handoff=true;handoffGood=0;handoffAt=millis();
 // Do not count tape encountered while searching as a new marker.
 Log.print("SEARCH recovered nonzero tape: ");printBits(p);
 Log.println(" | steering handoff; marker counting suspended until centre tape.");
}
void tick(){
 if(!active||!moving())return;
 unsigned long now=millis();
 if(powering){onMs+=now-lastTick;lastTick=now;}
 if(now-began>=MAX_TOTAL_MS){fail("Line missing: bounded search timeout.");return;}
 // Read the active array BEFORE ending an action, including the final return.
 if(now-checkAt>=CHECK_MS){
  checkAt=now;int p=readLine(front);
  if(p!=0){
   if(!confirming){stopped();confirming=true;good=0;}
   if(++good>=2){recovered(p);return;}
  }else{confirming=false;good=0;}
 }
 if(confirming)return;
 if(onMs>=duration()){
  stopped();onMs=0;
  if(++action>=21){fail("Line missing: both pivots at all three positions exhausted.");return;}
  announce();return;
 }
 if(now-pingAt>=PING_MS){
  // Account motor ON time separately from stationary ultrasonic sampling.
  stopped();if(!obstacleCheck())return;pingAt=millis();return;
 }
 if(!powering && millis()-offAt>=DEAD_MS)command();
}
bool handoffTick(bool f){
 if(!handoff)return false;
 int p=readLine(f),l=STRAIGHT_PWM,r=STRAIGHT_PWM;
 if(p==0){handoff=false;begin(f);return true;}
 if(p==2||p==3||p==6)++handoffGood;else handoffGood=0;
 if(handoffGood>=3){
  handoff=false;splitActive=false;
  if(!navigationComplete){Entrance::blackEpisode=true;Entrance::clearSamples=0;}
  Log.println("SEARCH: centre-present tape confirmed; normal navigation restored.");
  return false;
 }
 if(millis()-handoffAt>1000){handoff=false;stopFault("Recovered tape did not establish centre; route uncertain.");return true;}
 if(!pathClear(f,false))return true;
 if(p==1||p==3){l=FAST_PWM;r=SLOW_PWM;}
 if(p==4||p==6){l=SLOW_PWM;r=FAST_PWM;}
 lastDrivenPattern=-1;drive(f,p,l,r);return true;
}
} // namespace Recovery


void holdTrip();
namespace Soft101 {
const int PWM=85;
const unsigned long LIMIT_MS=1500;
bool active=false;
unsigned long began=0,pingAt=0,sampleAt=0;
void reset(){active=false;}
bool tick(bool front){
 int p=readLine(front);
 // Preserve tested special bypass entry/rejoin actions accepting split tape.
 bool special=!navigationComplete && (Entrance::turningLeft ||
   Entrance::rejoinState!=Entrance::REJOIN_IDLE ||
   (Entrance::takeBypass && Entrance::events==3 && !Entrance::rejoinDone));
 if(special || (!navigationComplete && Entrance::decisionPending)){
  if(active){Recovery::settleContext(millis()-began);active=false;}
  return false;
 }
 if(p!=5){
  if(active){
   motorsOff();Recovery::settleContext(millis()-began);active=false;
   if(p==0){Log.println("101 recovery -> 000: expanded search.");Recovery::begin(front);return true;}
   Log.print("101 recovery: steering pattern ");printBits(p);Log.println();
  }
  return false;
 }
 unsigned long now=millis();
 if(!active){
  motorsOff();active=true;began=now;pingAt=now-PING_MS;sampleAt=now-SAMPLE_MS;
  Log.println("101 overlap: slow straight movement; station counting suspended.");
 }
 // Do not let a persistent broad/split target cause unbounded travel.
 if(now-began>=LIMIT_MS){
  motorsOff();Recovery::settleContext(millis()-began);active=false;
  holdTrip();
  Log.println("HOLD: persistent 101; trip retained. Inspect route before Continue.");
  return true;
 }
 if(now-pingAt>=PING_MS){
  pingAt=now;
  if(!pathClear(front,false)){
   Recovery::settleContext(millis()-began);active=false;return true;
  }
 }
 // Fresh sample after pulseIn; hand it back next loop if the line changed.
 if(readLine(front)!=5){motorsOff();return true;}
 if(now-sampleAt>=SAMPLE_MS){
  sampleAt=now;lastDrivenPattern=-1;
  drive(front,5,PWM,PWM);
 }
 return true;
}
}

void startLeg(bool front) {
  Soft101::reset();
  Recovery::resetLeg();
  bool resume = front && phase==UNLOADING;
  motorsOff();
  splitActive=false;
  digitalWrite(BUZZER, LOW);

  int left, right;
  int pattern = readLine(front);
  Log.printf("Checking %s departure | line ", front ? "FRONT" : "REAR");
  printBits(pattern);
  Log.println();

  if (pattern!=0 && !(resume && pattern==7) && !wheelSpeeds(pattern, left, right)) {
    stopFault("Departure requires 001, 011, 010, 110 or 100.");
    return;
  }

  // The robot must see a clear path before the drivers are enabled.
  if (!pathClear(front, true)) return;

  // Use a fresh line reading after waiting for the echo.
  pattern = readLine(front);
  if (resume && pattern==7) left=right=STRAIGHT_PWM;
  else if (pattern!=0 && !wheelSpeeds(pattern, left, right)) {
    stopFault("Line changed during departure check.");
    return;
  }

  if (!resume) barsSeen = 0;
  clearSamples = 0;
  crossingBar = resume; // Re-arm only after clearing the bay just served.
  barEntered=millis();
  phase = front ? OUTBOUND : INBOUND;
  setIndicators();

  legStarted = lastPing = lastSample = millis();
  clearingNavigationExit=false;
  // Cross entrance only on first departure, and after passing WS1 on return.
  navigationComplete=front?resume:(destination>1);
  if(!navigationComplete){
    Entrance::begin(front);
    Log.println("ENTRANCE SECTION: four navigation markers, no station counting.");
  }
  if(pattern==0){Recovery::begin(front);return;}
  drive(front, pattern, left, right);
}

void dispatch(int mask) {
  if (phase != STORE) return;
  if(mask<1 || mask>7)return;
  if(Trials.count>=64){Log.println("Trial storage full: download CSV and restart at Store before further trials.");return;}
  int expected=String(Trials.scenario)=="I"?1:String(Trials.scenario)=="II"?5:String(Trials.scenario)=="III"?2:String(Trials.scenario)=="IV"?4:mask;
  if(mask!=expected){Log.println("Route differs from saved test scenario. Correct trial metadata or route first.");return;}
  Trials.begin(mask);
  route=mask; destination=(mask&4)?3:(mask&2)?2:1; bay=0; barsSeen=0;
  motorsOff();
  currentOutboundMs = 0;
  rangeRecorded = false;
  clearSelection();
  phase=ARMING; armedAt=millis(); setIndicators();
  Log.println("Route locked. Departure in 1.5 s.");
}

bool selectStation(int ws, const char* source) {
  if (phase != STORE) return false;
  if(ws<1 || ws>3)return false;

  selectedWS |= bitWS(ws);
  Log.printf("%s: WS%d selected; waiting for START.\n", source, ws);
  return true;
}

void removeStation(int ws) {
  if (phase!=STORE || ws<1 || ws>3 || !(selectedWS & bitWS(ws))) return;
  selectedWS &= ~bitWS(ws);
  removalTone=true; toneAt=millis(); digitalWrite(BUZZER,HIGH);
  Log.printf("Removed WS%d.\n",ws);
}

void startSelected(const char* source) {
  if (phase != STORE) {
    Log.printf("%s START refused: robot not ready at store.\n", source);
    return;
  }

  if (selectedWS == 0) {
    Log.printf("%s START blocked: select a workstation first.\n", source);
    return;
  }

  int ws = selectedWS;
  Log.printf("%s START: dispatching route mask %d.\n", source, ws);
  dispatch(ws);
}

void finishLeg(bool front) {
  motorsOff();
  arrived = millis();
  unsigned long elapsed = arrived - legStarted;
  clearSelection();

  if (front) {
    currentOutboundMs += elapsed; bay=barsSeen;
    if(Trials.active){auto &r=*Trials.latest();r.served|=bitWS(bay);r.lastOut=millis()-r.started;r.arrival[bay-1]=r.lastOut;}
    phase = UNLOADING;
    Log.printf("WS%d reached. Stopped; unloading for 15 seconds.\n",
                  bay);
  } else {
    completedWS = route;
    completedOutMs = currentOutboundMs;
    completedBackMs = elapsed;
    phase = STORE;
    if(Trials.active)Trials.latest()->storeAt=millis()-Trials.latest()->started;
    Trials.finish("COMPLETED","Controller reached Store; physical observations require operator confirmation.");
    Log.println("Store reached. Stopped. Trip complete.");
  }

  setIndicators();
  Log.printf("Travel-stage elapsed time: %lu ms.\n", elapsed);
}

int passingStation(bool front) {
  // WS3 outbound: pass WS1, WS2. WS3 return: pass WS2, WS1.
  return front ? barsSeen : destination - barsSeen;
}

void driveTick() {
  bool front = phase == OUTBOUND;
  unsigned long now = millis();
  if(Recovery::active){Recovery::tick();return;}
  if(now-legStarted-Recovery::excludedMs>=LEG_LIMIT_MS){stopFault("45-second travel-stage limit excluding search.");return;}
  if(Soft101::tick(front))return;
  if(Recovery::handoffTick(front))return;
  if((navigationComplete || !Entrance::decisionPending) && readLine(front)==0){
    if(Recovery::begin(front))Recovery::tick();
    return;
  }
  if(!navigationComplete){
    Entrance::tick();
    rangeRecorded=true;lastRangeFront=front;lastRangeCm=Entrance::lastCm;
    if(!Entrance::running){
      if(Entrance::events==4 &&
         String(Entrance::statusText).startsWith("Fourth episode:")){
        navigationComplete=true;clearingNavigationExit=true;motorsOff();exitSplitSeen=false;
        setIndicators();
        // Fourth navigation bar is under the array. Clear it before arming WS1/Store.
        crossingBar=true;clearSamples=0;barEntered=millis();
        lastDrivenPattern=-1;
        Log.println(front?
          "Entrance exit reached: clear marker, then next bar is WS1.":
          "Entrance exit reached: clear marker, then next bar is Store.");
      }else if(Entrance::lastCm>=0 && Entrance::lastCm<=STOP_CM &&
               String(Entrance::statusText)=="Obstacle within 20 cm"){
        beforePause=phase;pausedDeparture=false;pauseFront=front;
        phase=PAUSED;pauseAt=lastPing=millis();clearCount=0;
        motorsOff();setIndicators();
        Log.printf("PAUSED: entrance obstacle at %.1f cm. Automatic restart enabled.\n",lastRangeCm);
      }else stopFault(Entrance::statusText);
    }
    return;
  }

  if (now - legStarted - Recovery::excludedMs >= LEG_LIMIT_MS) {
    stopFault("45-second travel-stage limit.");
    return;
  }

  if (now - lastPing >= PING_MS) {
    lastPing = now;
    if (!pathClear(front, false)) return;
    now = millis();

    if (now - legStarted - Recovery::excludedMs >= LEG_LIMIT_MS) {
      stopFault("45-second travel-stage limit.");
      return;
    }
  }

  if (crossingBar && now - barEntered >= BAR_CLEAR_LIMIT_MS) {
    stopFault("Pass-through bar did not clear within 1 second.");
    return;
  }

  if (now - lastSample < SAMPLE_MS) return;
  lastSample = now;

  int pattern = readLine(front);

  if(pattern==0){Recovery::begin(front);return;}

  if(!overlapAllowed(pattern)){
    stopFault("101 overlap exceeded 300 ms.");return;
  }
  if(pattern==5){
    clearSamples=0; // Neither a workstation nor a cleared navigation marker.
    drive(front,pattern,Soft101::PWM,Soft101::PWM);return;
  }

  if (pattern == 0b111) {
    clearSamples = 0;

    if (!crossingBar) {
      ++barsSeen;
      if(barsSeen>destination){stopFault("Station count exceeded destination.");return;}
      if (front ? ((route & bitWS(barsSeen)) != 0) : barsSeen == destination) {
        finishLeg(front);
        return;
      }

      crossingBar = true;
      barEntered = now;
      Log.printf("%s: bar %d of %d; passing WS%d.\n",
                    front ? "Outbound" : "Return",
                    barsSeen, destination, passingStation(front));
    }

    // There is no left/right information over a broad black bar.
    drive(front, pattern, STRAIGHT_PWM, STRAIGHT_PWM);
    return;
  }

  int left, right;
  if (!wheelSpeeds(pattern, left, right)) {
    stopFault("Line missing or ambiguous.");
    Log.print("Line at stop: ");
    printBits(pattern);
    Log.println();
    return;
  }

  drive(front, pattern, left, right);

  if(crossingBar && clearingNavigationExit && pattern!=0b010){
    clearSamples=0;return; // Require centred tape before arming WS1/Store.
  }
  if (crossingBar && ++clearSamples >= CLEAR_SAMPLES_NEEDED) {
    crossingBar = false;
    if(clearingNavigationExit)
      Log.println(front?"Navigation exit cleared: WS1 bar armed.":
                           "Navigation exit cleared: actual Store bar armed.");
    else
      Log.printf("WS%d bar cleared in %lu ms; next bar armed.\n",
                    passingStation(front), now - barEntered);
    bool wasNavigationExit=clearingNavigationExit;
    clearingNavigationExit=false;
    // Return bars before the entrance are WS(dest-1), ..., WS1.
    // Start rear navigation only after WS1 has cleared; next station bar is Store.
    if(!front && !wasNavigationExit && barsSeen==destination-1){
      navigationComplete=false;Entrance::begin(false);
      Log.println("WS1 cleared on return: entrance navigation begins.");
    }
  }
}

// A manual hold preserves direction, station count and elapsed moving time.
// Operator STOP retains state. Faults and Cancel remain non-resumable.
void holdTrip(){
  if(Soft101::active){
    Recovery::settleContext(millis()-Soft101::began);Soft101::reset();
  }
  if(Recovery::active)Recovery::settleContext(millis()-Recovery::began);
  Recovery::abort();
  motorsOff();digitalWrite(BUZZER,LOW);
  if(phase==FAULT || phase==STORE || phase==MANUAL_HOLD)return;
  if(phase!=PAUSED){
    beforePause=phase;pauseFront=phase!=INBOUND;
    pausedDeparture=false;pauseAt=millis();
  }
  clearCount=0;phase=MANUAL_HOLD;setIndicators();
  Log.println("STOPPED: mission retained. Resume only if robot has not been moved. X cancels.");
}
void continueTrip(){
  if(phase!=MANUAL_HOLD)return;
  if(beforePause==ARMING){
    phase=ARMING;armedAt=millis();setIndicators();
    Log.println("Resume: departure delay restarted, 1.5 s.");return;
  }
  if(beforePause==UNLOADING){
    phase=PAUSED;clearCount=0;lastPing=millis()-PING_MS;
    Log.println("Resume: clearance check before remaining unloading wait.");return;
  }
  int p=readLine(pauseFront),l,r;
  bool knownNavBar=!navigationComplete && Entrance::blackEpisode && p==7;
  bool knownNavSplit=!navigationComplete && p==5 &&
    (Entrance::turningLeft ||
     (Entrance::takeBypass && Entrance::events==3 && !Entrance::rejoinDone) ||
     (Entrance::straightGate && Entrance::events==2 && !Entrance::takeBypass));
  if(p!=0 && !wheelSpeeds(p,l,r) && !(crossingBar && p==7) && !knownNavBar && !knownNavSplit){
    Log.println("Continue refused: line or station position uncertain.");return;
  }
  // Use the existing obstacle-resume gate, including two seconds of valid clearance.
  phase=PAUSED; clearCount=0;lastPing=millis()-PING_MS;
  Log.println("CONTINUE: checking clearance before motion.");
}
void missionTick() {
  if(removalTone && millis()-toneAt>=250){removalTone=false;digitalWrite(BUZZER,LOW);}
  if(phase==PAUSED){
    unsigned long now=millis();
    if(now-lastPing<PING_MS)return;
    lastPing=now;
    lastRangeCm=measureRange(pauseFront);
    if(lastRangeCm<0){clearCount=0;return;}
    if(lastRangeCm<30.0f){clearCount=0;return;}
    if(clearCount++==0)clearAt=millis();
    if(millis()-clearAt<2000)return;
    phase=beforePause;
    Log.println("Path clear for 2 s. Rechecking line before resuming.");
    if(beforePause==UNLOADING){
      arrived+=millis()-pauseAt;
      setIndicators();Log.println("Remaining unloading wait resumed.");return;
    }
    if(pausedDeparture){startLeg(pauseFront);return;}
    unsigned long heldMs=millis()-pauseAt;
    legStarted+=heldMs;
    if(splitActive)splitAt+=heldMs;
    if(!navigationComplete) Entrance::resumeAfterHold(heldMs);
    if(crossingBar)barEntered+=heldMs;
    if(exitSplitSeen)exitSplitAt+=heldMs;
    lastSample=millis()-SAMPLE_MS;
    setIndicators();driveTick();return;
  }
  if(phase==ARMING){if(millis()-armedAt>=1500)startLeg(true);return;}
  if (moving()) {
    driveTick();
  } else if (phase == UNLOADING) {
    unsigned long elapsed = millis() - arrived;

    // Three 0.7-second beeps within the 15-second unloading period.
    bool sounding = elapsed < 2700 && elapsed % 1000 < 700;
    digitalWrite(BUZZER, sounding ? HIGH : LOW);

    if (elapsed >= UNLOAD_MS) startLeg(bay<destination);
  }
}

// =============================================================
// 7. PHYSICAL BUTTON PANEL
// =============================================================

int decodeButton(int adc) {
  if (adc <= 350)                 return 1;
  if (adc >= 1050 && adc <= 1500) return 2;
  if (adc >= 1750 && adc <= 2200) return 3;
  if (adc >= 2400 && adc <= 2850) return KEY_START;
  if (adc >= 3700)                return KEY_IDLE;
  return KEY_UNKNOWN;
}

void pollButtons() {
  // A fresh released button is required after each phase transition.
  static Phase panelPhase=STORE;
  if(panelPhase!=phase){
    panelPhase=phase;held=0;panelArmed=false;
    candidateKey=KEY_UNKNOWN;candidateSince=millis();
  }
  if(phase!=STORE && phase!=FAULT)return;
  int key=decodeButton(analogRead(BUTTON_ADC));
  unsigned long now=millis();
  if(key!=candidateKey){candidateKey=key;candidateSince=now;return;}
  if(now-candidateSince<BUTTON_STABLE_MS)return;
  if(key==KEY_IDLE){
    int k=held;held=0;panelArmed=true;
    unsigned long duration=candidateSince-pressedAt;
    if(phase==FAULT){
      if(k==KEY_START && duration>=3000){
        // Long press is the operator's confirmation of manual return to Store.
        clearFaultAtStore("BUTTON: 3-second START hold");
        held=0;panelArmed=false; // Clear NEVER also dispatches a mission.
      }else if(k==KEY_START)Log.println("To clear: return robot to Store, hold START 3 s, then release.");
      return;
    }
    if(k==KEY_START)startSelected("BUTTON");
    else if(k>=1 && k<=3){
      if(duration>=2000)removeStation(k);else selectStation(k,"BUTTON");
    }
  }else if(panelArmed){held=key;pressedAt=candidateSince;panelArmed=false;}
  else if(key!=held)held=0;
}

// =============================================================
// 8. PHONE DASHBOARD - SERVED DIRECTLY BY THE ESP32
// =============================================================

static const char DASHBOARD[] = R"PAGE(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ONYE-OZI Dispatch</title>
<style>
*{box-sizing:border-box}
body{font:17px system-ui,sans-serif;background:#eaf0f2;color:#152b33;
     margin:0;padding:15px}
main{max-width:560px;margin:auto;background:white;border-radius:15px;padding:20px}
h1{margin:0}h2{font-size:1.2rem;margin-bottom:6px}
p{margin:7px 0}.muted{color:#4d626b;font-size:.92rem}
.lamps{display:flex;justify-content:space-around;margin:18px 0}
.lamp{text-align:center;font-weight:650}
.dot{display:block;width:40px;height:40px;border-radius:50%;background:#40484d;
     border:3px solid #29363c;margin:0 auto 4px}
#yellow.on{background:#ffd400}#red.on{background:#fa3939}#green.on{background:#37c76b}
.box{background:#f2f6f7;border-radius:8px;padding:12px;margin:10px 0}
button{font:inherit;font-weight:650;border:1px solid #819299;border-radius:8px;
       padding:11px 14px;margin:4px 2px}
button:disabled{opacity:.45}.stop{background:#9e2430;color:white}
.clear{background:#ffdf86;color:#352700}
[hidden]{display:none!important}
.bay[aria-pressed="true"]{background:#075a62;color:white;border-color:#075a62}
.bay[aria-pressed="true"]::before{content:"✓ "}
</style>
</head>

<body><main>
<h1>ONYE-OZI</h1><p>Firmware v4.3.4 | Unloading: 15 s</p><p><strong>WS1, WS2, WS3 and multiple deliveries</strong></p>
<p id="link" class="muted">Connecting to robot...</p>

<div class="lamps">
  <div class="lamp"><span id="yellow" class="dot"></span>Ready</div>
  <div class="lamp"><span id="red" class="dot"></span>Transit</div>
  <div class="lamp"><span id="green" class="dot"></span>At workstation</div>
</div>

<div class="box" aria-live="polite">
  <h2 id="state">Waiting for status</h2>
  <p id="detail"></p>
  <p id="range" class="muted"></p>
</div>

<h2>Dispatch</h2><p>Tap a station to select it. Tap again to remove it.</p>
<form method="post" action="/select" id="stationForm">
  <button class="bay" name="ws" value="1" disabled>WS1</button>
  <button class="bay" name="ws" value="2" disabled>WS2</button>
  <button class="bay" name="ws" value="3" disabled>WS3</button>
</form>


<p id="route"></p>
<form method="post" action="/start">
  <button id="start" disabled>START</button>
</form>

<form method="post" action="/hold"><button id="hold" hidden>Pause trip</button></form>
<form method="post" action="/continue" onsubmit="return confirm('Has the robot remained in position? Resume only if it has not been moved.');"><button id="cont" hidden>Resume trip</button></form>
<form method="post" action="/stop">
  <button class="stop">STOP - retain trip</button>
</form>

<form method="post" action="/cancel" onsubmit="return confirm('Discard this mission? Resume will no longer be available.');"><button>Cancel mission</button></form>
<form id="clearForm" method="post" action="/clear" hidden
      onsubmit="return confirm('Is ONYE-OZI physically back at the store? Clearing will not start the motors.');">
  <button class="clear" name="atStore" value="yes">Clear fault - robot is at store</button>
</form>

<div class="box">
  <strong>Last completed trip</strong>
  <p id="trip">Waiting for robot...</p>
</div>

<section class="box">
<h2>Trial records — firmware 4.2</h2>
<p id="sensors">Sensor readings pending</p>
<p id="evidence">No trial yet</p>
<p class="muted">Times describe software states and motor commands, not measured wheel motion. RAM only: download before reset or power-off. Up to 64 trials; recent log keeps 160 lines.</p>
<form method="post" action="/trial-meta">
<label>Next trial scenario <select name="scenario"><option>OTHER</option><option>I</option><option>II</option><option>III</option><option>IV</option></select></label><br>
<label>Outward payload (g) <input name="payload" type="number" min="0" max="10000" step="0.1" placeholder="Measured payload"></label><br>
<label>Battery before trip (V) <input name="battery" type="number" min="0" max="20" step="0.01" placeholder="Meter reading"></label><br>
<button id="metaSave">Save next-trial details</button>
</form>
<p class="muted">Save details at Store before START. They persist for following trials until changed. Payload is a record field, not permission to exceed the tested load.</p>
<details><summary>Add physical observations to a finished trial</summary>
<form method="post" action="/trial-observations">
<label>Trial number <input name="trial" id="observationTrial" type="number" min="1" required></label><br>
<label>Contact <select name="contact"><option value="">Unrecorded</option><option value="0">No</option><option value="1">Yes</option></select></label>
<label>Manual intervention <select name="intervention"><option value="">Unrecorded</option><option value="0">No</option><option value="1">Yes</option></select></label><br>
<p>Signed stopping error (mm), positive beyond the bar in travel direction. Leave unmeasured fields blank.</p>
<label>WS1 <input name="ws1" type="number" step="0.1"></label><br>
<label>WS2 <input name="ws2" type="number" step="0.1"></label><br>
<label>WS3 <input name="ws3" type="number" step="0.1"></label><br>
<label>Store <input name="store" type="number" step="0.1"></label><br>
<label>Minimum physical obstacle clearance (mm) <input name="clearance" type="number" min="0" step="0.1"></label><br>
<label>Battery after trip (V) <input name="batteryAfter" type="number" min="0" max="20" step="0.01"></label><br>
<button>Save observations for this trial</button>
</form></details>
<p><a href="/trials.csv">Download trial CSV</a> | <a href="/log.txt">Download recent log</a></p>
</section>
<details class="box" open><summary>Wireless live log</summary>
<p class="muted">Updates automatically. Readings are chassis left / centre / right. Black = 1. This page does not calibrate sensors.</p>
<pre id="liveLog" style="white-space:pre-wrap;max-height:280px;overflow:auto;font-size:12px">Waiting for log...</pre>
</details>

<script>
const el = id => document.getElementById(id);

function bays(m){return [1,2,3].filter(n=>m & (1<<(n-1))).map(n=>'WS'+n).join(' → ');}
function paintLamps(p) {
  el('yellow').classList.toggle('on', p === 'STORE' || p === 'ARMING');
  el('red').classList.toggle('on', p === 'OUTBOUND' || p === 'INBOUND');
  el('green').classList.toggle('on', p === 'UNLOADING');
}

function controls(ready, selected, fault) {
  document.querySelectorAll('.bay').forEach(b => {
    const on=!!(selected & (1<<(Number(b.value)-1)));
    b.disabled=!ready; b.setAttribute('aria-pressed',String(on));
    b.formAction=on?'/remove':'/select';
  });
  
  el('start').disabled = !ready || !selected;
  el('clearForm').hidden = !fault;
}

function render(s) {
  const p = s.phase;
  paintLamps(p);
  el('hold').hidden=!(p==='OUTBOUND'||p==='INBOUND');
  el('cont').hidden=p!=='HOLD';
  const plan=p==='STORE'?s.selected:s.route;
  el('route').textContent=plan && p!=='FAULT'?'Route: Store → '+bays(plan)+' → Store':'';
  controls(p === 'STORE', p==='STORE'?s.selected:p==='FAULT'?0:s.route, p === 'FAULT');
  el('link').textContent = 'Connected | status updates automatically';

  let title = '', detail = '';
  if (p === 'STORE') {
    title = 'Ready at store';
    detail = s.selected
      ? `${bays(s.selected)} selected. Press START to dispatch.`
      : 'Select one or more workstations.';
  } else if(p==='HOLD'){
    title='Stopped - trip retained';detail='Do not move robot. Resume checks clearance; Cancel mission discards the trip.';
  } else if (p === 'PAUSED') {
    title=s.cm<0?'No echo — waiting for range':'Obstacle — automatic restart pending';
    detail='Keep clear. Restarts after 2 seconds of clear readings. STOP retains the trip.';
  } else if (p === 'ARMING') {
    title='Departure delay'; detail='Route locked. Stand clear.';
  } else if (p === 'OUTBOUND' || p === 'INBOUND') {
    title = p === 'OUTBOUND'
      ? `Outbound toward WS${[1,2,3].find(n=>n>s.bars && (s.route & (1<<(n-1)))) || s.dest}`
      : `Returning from WS${s.dest} to store`;
    detail = s.navDone ? `Station bars: ${s.bars} of ${s.dest}.` : `Entrance navigation: ${s.navBars} of 4 crossings. ${s.navStatus}`;
  } else if (p === 'UNLOADING') {
    title = `Unloading at WS${s.bay}`;
    detail = `Departure check begins in ${s.seconds} s.`;
  } else {
    title = 'Stopped - mission cancelled';
    detail = s.fault +
      ' Return the robot to the store manually, then tap Clear fault.';

  }

  if(s.search && (p==='OUTBOUND'||p==='INBOUND')){
    title='Searching for guide line';
    detail=s.searchStatus+'. Keep clear; STOP retains the trip.';
  }
  el('state').textContent = title;
  el('detail').textContent = detail;

  el('range').textContent = s.rangeSide === 'NONE'
    ? 'No mission range measurement yet.'
    : `Last ${s.rangeSide} measurement: ` +
      (s.cm < 0 ? 'no echo.' : `${s.cm.toFixed(1)} cm.`);

  el('trip').textContent = s.doneWS
    ? `${bays(s.doneWS)} | Outbound: ${(s.outMs/1000).toFixed(3)} s | Return: ${(s.backMs/1000).toFixed(3)} s | Total travel-stage: ${((s.outMs+s.backMs)/1000).toFixed(3)} s`
    : 'No completed trip since power-up.';
}

async function poll() {
  const controller = new AbortController();
  const timer = setTimeout(() => controller.abort(), 1800);
  try {
    const response = await fetch('/status', {
      cache: 'no-store', signal: controller.signal
    });
    if (!response.ok) throw Error('No status');
    render(await response.json());
  } catch (e) {
    el('hold').hidden=el('cont').hidden=true; paintLamps(''); el('route').textContent='';
    controls(false, 0, false);
    el('link').textContent = 'No recent reply from ONYE-OZI';
    el('state').textContent = 'Robot status unconfirmed';
    el('detail').textContent =
      'Check Wi-Fi. A lost phone connection does not stop the robot.';
    el('range').textContent = '';
  } finally {
    clearTimeout(timer);
    setTimeout(poll, 750);
  }
}
poll();
let logSequence=0;
const pattern=n=>n.toString(2).padStart(3,'0');
async function reportPoll(){
  try{
    const response=await fetch('/evidence',{cache:'no-store',signal:AbortSignal.timeout(1800)});
    if(!response.ok)throw Error('No evidence response');
    const e=await response.json(),seconds=n=>(n/1000).toFixed(2);
    el('sensors').textContent=`Raw sensors: FRONT ${pattern(e.front)} | REAR ${pattern(e.rear)}`;
    el('evidence').textContent=`Trial ${e.id} | ${e.outcome} | Total ${seconds(e.total)} s | Drive commanded: outward ${seconds(e.out)} s, return ${seconds(e.back)} s | Travel stationary ${seconds(e.stationary)} s | Unloading ${seconds(e.dwell)} s | Clearance waiting ${seconds(e.wait)} s | Operator hold ${seconds(e.hold)} s`;
    if(document.activeElement!==el('observationTrial')&&!el('observationTrial').value&&e.id)el('observationTrial').value=e.id;
    el('metaSave').disabled=e.active || el('state').textContent!=='Ready at store';
    const logs=await fetch('/logs?after='+logSequence,{cache:'no-store',signal:AbortSignal.timeout(1800)});
    if(!logs.ok)throw Error('No log response');
    const seq=Number(logs.headers.get('X-Log-Sequence')||0);
    if(seq<logSequence){logSequence=0;el('liveLog').textContent='Controller restarted. Previous RAM records lost.\n';}
    else {
      const text=await logs.text();
      if(text){el('liveLog').textContent=(logSequence?el('liveLog').textContent:'')+text;
        el('liveLog').textContent=el('liveLog').textContent.split('\n').slice(-180).join('\n');
        el('liveLog').scrollTop=el('liveLog').scrollHeight;}
      logSequence=seq;
    }
  }catch(e){el('sensors').textContent='Live sensor readings unconfirmed — check Wi-Fi.';}
  finally{setTimeout(reportPoll,1000);}
}
reportPoll();

</script>
</main></body></html>
)PAGE";

void sendStatus() {
  unsigned long seconds = 0;
  if (phase == UNLOADING) {
    unsigned long elapsed = millis() - arrived;
    if (elapsed < UNLOAD_MS)
      seconds = (UNLOAD_MS - elapsed + 999) / 1000;
  }

  // This endpoint only reads memory; it does not ping or drive the robot.
  // All text placed in JSON is fixed text from this sketch.
  char data[1024];
  snprintf(data, sizeof(data),
    "{\"phase\":\"%s\",\"selected\":%d,\"dest\":%d,\"bars\":%d,"
    "\"route\":%d,\"bay\":%d,\"seconds\":%lu,\"fault\":\"%s\",\"rangeSide\":\"%s\",\"cm\":%.1f,"
    "\"doneWS\":%d,\"outMs\":%lu,\"backMs\":%lu,\"navDone\":%s,\"navBars\":%d,\"navStatus\":\"%s\",\"search\":%s,\"searchStatus\":\"%s\"}",
    phaseName(), selectedWS, destination, barsSeen, route, bay, seconds, faultReason,
    rangeRecorded ? (lastRangeFront ? "FRONT" : "REAR") : "NONE",
    lastRangeCm, completedWS, completedOutMs, completedBackMs,
    navigationComplete?"true":"false",Entrance::events, Entrance::statusText, Recovery::active?"true":"false", Recovery::status);

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", data);
}

void redirectHome() {
  // A browser refresh reads the page rather than repeating a command.
  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

bool reportDownloadAllowed(){
  return phase==STORE || phase==FAULT || phase==MANUAL_HOLD;
}
void sendEvidence(){
  Trials.tick();auto r=Trials.latest();
  String j="{\"firmware\":\"4.3.4\",\"count\":"+String(Trials.count);
  j+=",\"active\":"+String(Trials.active?"true":"false");
  j+=",\"front\":"+String(readLine(true))+",\"rear\":"+String(readLine(false));
  j+=",\"total\":"+String(r?r->total:0)+",\"id\":"+String(r?r->id:0);
  j+=",\"out\":"+String(r?r->ms[TrialRecorder::OUT_PWM]:0);
  j+=",\"back\":"+String(r?r->ms[TrialRecorder::BACK_PWM]:0);
  j+=",\"stationary\":"+String(r?r->ms[TrialRecorder::OUT_IDLE]+r->ms[TrialRecorder::BACK_IDLE]:0);
  j+=",\"dwell\":"+String(r?r->ms[TrialRecorder::DWELL]:0);
  j+=",\"wait\":"+String(r?r->ms[TrialRecorder::WAIT]:0);
  j+=",\"hold\":"+String(r?r->ms[TrialRecorder::HOLD]:0);
  j+=",\"outcome\":\""+String(r?r->outcome:"NONE")+"\"}";
  server.sendHeader("Cache-Control","no-store");server.send(200,"application/json",j);
}
bool readNumber(const String &value,float &out,float lo,float hi){
  if(!value.length())return false;char *end=nullptr;
  float n=strtof(value.c_str(),&end);
  if(end==value.c_str() || *end!=0 || !isfinite(n) || n<lo || n>hi)return false;
  out=n;return true;
}
void setupEvidenceRoutes(){
  server.on("/evidence",HTTP_GET,sendEvidence);
  server.on("/logs",HTTP_GET,[](){
    uint32_t after=server.arg("after").toInt();
    server.sendHeader("Cache-Control","no-store");
    server.sendHeader("X-Log-Sequence",String(Log.seq));
    server.send(200,"text/plain; charset=utf-8",Log.text(after));
  });
  server.on("/trials.csv",HTTP_GET,[](){
    if(!reportDownloadAllowed()){server.send(409,"text/plain","Stop/hold the robot before downloading.");return;}
    server.sendHeader("Cache-Control","no-store");
    server.sendHeader("Content-Disposition","attachment; filename=ONYE_OZI_v4_3_4_trials.csv");
    server.send(200,"text/csv; charset=utf-8",Trials.csv());
  });
  server.on("/log.txt",HTTP_GET,[](){
    if(!reportDownloadAllowed()){server.send(409,"text/plain","Stop/hold the robot before downloading.");return;}
    server.sendHeader("Cache-Control","no-store");
    server.sendHeader("Content-Disposition","attachment; filename=ONYE_OZI_recent_log.txt");
    server.send(200,"text/plain; charset=utf-8",Log.text());
  });
  server.on("/trial-meta",HTTP_POST,[](){
    if(phase!=STORE || Trials.active){server.send(409,"text/plain","Metadata can only change at Store.");return;}
    String scenario=server.arg("scenario");
    if(scenario!="I"&&scenario!="II"&&scenario!="III"&&scenario!="IV"&&scenario!="OTHER"){
      server.send(400,"text/plain","Invalid scenario");return;
    }
    float payload=-1,battery=-1;
    String p=server.arg("payload"),v=server.arg("battery");
    if((p.length()&&!readNumber(p,payload,0,10000)) || (v.length()&&!readNumber(v,battery,0,20))){
      server.send(400,"text/plain","Invalid mass or voltage");return;
    }
    snprintf(Trials.scenario,sizeof(Trials.scenario),"%s",scenario.c_str());
    Trials.payload=payload;Trials.battery=battery;
    Log.println("Trial metadata saved. Values are operator-entered, not sensed.");redirectHome();
  });
  server.on("/trial-observations",HTTP_POST,[](){
    int id=server.arg("trial").toInt();
    if(!reportDownloadAllowed() || id<1 || id>Trials.count || (Trials.active && id==Trials.count)){
      server.send(409,"text/plain","Choose a finished trial while robot is stopped.");return;
    }
    auto &r=Trials.rows[id-1];
    const char* keys[]={"ws1","ws2","ws3","store","clearance"};
    float n[5];for(int i=0;i<5;i++){
      String a=server.arg(keys[i]);n[i]=i==4?-1:-9999;
      if(a.length()&&!readNumber(a,n[i],i==4?0:-5000,5000)){
        server.send(400,"text/plain","Invalid measured distance");return;
      }
    }
    String contact=server.arg("contact"), intervention=server.arg("intervention");
    if((contact!=""&&contact!="0"&&contact!="1") || (intervention!=""&&intervention!="0"&&intervention!="1")){
      server.send(400,"text/plain","Invalid observation");return;
    }
    float batteryAfter=-1;String v=server.arg("batteryAfter");
    if(v.length()&&!readNumber(v,batteryAfter,0,20)){server.send(400,"text/plain","Invalid battery voltage");return;}
    for(int i=0;i<3;i++)r.wsError[i]=n[i];r.storeError=n[3];r.clearance=n[4];
    r.contact=contact.length()?contact.toInt():-1;
    r.intervention=intervention.length()?intervention.toInt():-1;
    r.batteryAfter=batteryAfter;
    Log.printf("Manual observations saved for trial %d.\n",id);redirectHome();
  });
}

void setupPhone() {
  WiFi.mode(WIFI_AP);

  if (!WiFi.softAP(WIFI_NAME, WIFI_PASSWORD)) {
    Log.println("Wi-Fi unavailable. Physical buttons and serial still work.");
    return;
  }

  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "text/html; charset=utf-8", DASHBOARD);
  });

  server.on("/status", HTTP_GET, sendStatus);

  server.on("/select", HTTP_POST, []() {
    String value = server.arg("ws");
    if (value == "1" || value == "2" || value == "3")
      selectStation(value.toInt(), "PHONE");
    redirectHome();
  });

  server.on("/remove",HTTP_POST,[](){String v=server.arg("ws");if(v=="1"||v=="2"||v=="3")removeStation(v.toInt());redirectHome();});
  server.on("/hold",HTTP_POST,[](){holdTrip();redirectHome();});
  server.on("/continue",HTTP_POST,[](){continueTrip();redirectHome();});
  server.on("/start", HTTP_POST, []() {
    startSelected("PHONE");
    redirectHome();
  });

  server.on("/cancel",HTTP_POST,[](){
    stopFault("Operator cancelled mission; resume unavailable.");redirectHome();
  });
  server.on("/stop", HTTP_POST, []() {
    holdTrip();
    redirectHome();
  });

  server.on("/clear", HTTP_POST, []() {
    // Require both an actual fault and the store-confirmation form.
    if (server.arg("atStore") == "yes")
      clearFaultAtStore("PHONE");
    redirectHome();
  });

  setupEvidenceRoutes();
  server.begin();
  wifiReady = true;

  Log.print("Phone panel ready. Open http://");
  Log.println(WiFi.softAPIP());
}

// =============================================================
// 9. SERIAL MONITOR
// =============================================================

void stationaryTest() {
  if (phase != STORE && phase != FAULT) {
    Log.println("T ignored during a mission. S cancels.");
    return;
  }

  motorsOff();
  Log.print("TEST | FRONT "); printBits(readLine(true));
  Log.print(" | REAR "); printBits(readLine(false));

  // A bench test does not overwrite the recorded obstacle/fault distance.
  float cm = measureRange(true);
  if (cm < 0) Log.println(" | FRONT no echo | drivers OFF");
  else Log.printf(" | FRONT %.1f cm | drivers OFF\n", cm);
}

void handleSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c >= 'a' && c <= 'z') c -= ('a' - 'A');
    if (c == '\r' || c == '\n' || c == ' ') continue;

    if (c == 'S') {
      holdTrip();
      while (Serial.available()) Serial.read();
      return;
    } else if(c=='R') {
      continueTrip();
    } else if(c=='X') {
      stopFault("Operator cancelled mission; resume unavailable.");
    } else if (c == 'C') {
      clearFaultAtStore("SERIAL");
    } else if (c == 'T') {
      stationaryTest();
    } else if (c == 'B') {
      Log.printf("BUTTON ADC: %d\n", analogRead(BUTTON_ADC));
    } else if (c == 'M' || (c >= '1' && c <= '3')) {
      if (phase == STORE) dispatch(bitWS(c == 'M' ? 1 : c - '0'));
      else Log.println("Start refused: mission active or fault not cleared.");
    }
  }
}

// =============================================================
// 10. SETUP AND MAIN LOOP
// =============================================================

void setup() {
  setDrivePower(false);
  pinMode(DRIVE_EN, OUTPUT);

  for (int pin : MOTOR_PINS) pinMode(pin, OUTPUT);
  motorsOff();

  for (int pin : FRONT_LINE) pinMode(pin, INPUT);
  for (int pin : REAR_LINE)  pinMode(pin, INPUT);

  pinMode(FRONT_TRIG, OUTPUT); digitalWrite(FRONT_TRIG, LOW);
  pinMode(REAR_TRIG, OUTPUT);  digitalWrite(REAR_TRIG, LOW);
  pinMode(FRONT_ECHO, INPUT);
  pinMode(REAR_ECHO, INPUT);

  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  pinMode(BUTTON_ADC, INPUT);
  analogReadResolution(12);

  clearSelection();
  setIndicators();

  Serial.begin(115200);
  Log.println("ONYE-OZI v4.3.4: RAM trial records, wireless log, 15 s unloading. Download before power-off.");
  setupPhone();
}

void loop() {
  Trials.tick();
  handleSerial();
  pollButtons();
  missionTick();

  if (wifiReady) server.handleClient();
  Trials.tick();
}
