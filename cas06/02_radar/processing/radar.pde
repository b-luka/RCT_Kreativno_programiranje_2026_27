import processing.serial.*;

Serial myPort;
int angle;
float distance;

void setup() {
  size(640, 440);
  printArray(Serial.list());
  myPort = new Serial(this, Serial.list()[1], 9600);
  myPort.bufferUntil('\n');
  background(6);
}

void draw() {
  noStroke();
  fill(6, 18);                  // postepeno briše stare tačke
  rect(0, 0, width, height);    // crtanjem providnih pravougaonika preko njih
  
  // pretvaranje distance u opseg piksela i pretvaranje polarnih koordinata u Dekartove
  float r = map(constrain(distance, 0, 100), 0, 100, 0, 260);
  float x = width / 2 + r * cos(radians(angle));
  float y = height - 20 - r * sin(radians(angle));
  
  fill(0, 255, 0);
  ellipse(x, y, 6, 6);
}

void serialEvent(Serial p) {
  String data = trim(p.readStringUntil('\n'));
  String[] parts = split(data, ",");
  if (parts.length == 2) {
    angle = int(parts[0]);
    distance = float(parts[1]);
  }
}
