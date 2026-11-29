import processing.serial.*;

Serial myPort;
float distance;

void setup() {
  size(640, 200);
  printArray(Serial.list());
  myPort = new Serial(this, Serial.list()[0], 9600);
  delay(500);
  myPort.clear();
  myPort.bufferUntil('\n');
}

void draw() {
  background(16);
  
  fill(240);
  textSize(22);
  text("Distance: " + nf(distance, 0, 1) + " cm", 36, 48);
  
  fill(62, 232, 216);
  rect(36, 80, map(constrain(distance, 0, 200), 0, 200, 0, width - 80), 36, 4);
}

void serialEvent(Serial p) {
  String data = trim(p.readStringUntil('\n'));
  distance = float(data);
}
