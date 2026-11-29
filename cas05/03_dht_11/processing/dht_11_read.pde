import processing.serial.*;

Serial myPort;
float temperature, humidity;
PrintWriter log;

void setup() {
  size(640, 360);
  printArray(Serial.list());
  myPort = new Serial(this, Serial.list()[0], 9600);
  delay(500);
  myPort.clear();
  
  myPort.bufferUntil('\n');

  log = createWriter("climate.csv");
  log.println("millis,temp,hum");
}

void draw() {
  background(16);
  
  fill(255, 92, 77);
  rect(40, 140, map(temperature, 0, 40, 0, 520), 28, 4);
  fill(62, 232, 216);
  rect(40, 184, map(humidity, 0, 100, 0, 520), 28, 4);
  
  if (temperature > 30) {
    fill(255, 80, 80);
    text("HIGH TEMPERATURE!", 40, 260);
  } else if (humidity < 30) {
    fill(80, 160, 255);
    text("LOW HUMIDITY!", 40, 260);
  }

  fill(260);
  textSize(22);
  text("Temperature: " + nf(temperature, 0, 1) + " C", 40, 60);
  text("Humidity: " + nf(humidity, 0, 1) + " %", 40, 96);
}

void serialEvent(Serial p) {
  String data = p.readStringUntil('\n');
  if (data == null) return;
  
  data = trim(data);
  String[] values = split(data, ",");
  
  if (values.length == 2) {
    temperature = float(values[0]);
    humidity = float(values[1]);
    
    log.println(millis() + "," + temperature + "," + humidity);
    log.flush();
  }
}
