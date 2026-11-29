ParticleSystem ps;
Ball b;
ArrayList<Brick> bricks;
Paddle paddle;

int score = 0;
int lives = 3;
boolean gameOver = false;
boolean gameWon = false;

void setup() {
  size(640, 440);
  startNewGame();
}

void startNewGame() {
  b = new Ball(width / 2, height / 2, 16, color(255));
  paddle = new Paddle(width / 2, height - 30, 100, 14, color(90, 180, 255));
  ps = new ParticleSystem();
  bricks = new ArrayList<Brick>();
  
  score = 0;
  lives = 3;
  gameOver = false;
  gameWon = false;
  
  int rows = 4;
  int cols = 8;
  float margin = 20;
  float brickW = (width - 2 * margin) / cols;
  float brickH = 24;
  
  color[] rowColors = {
    color(235, 80, 80),
    color(245, 160, 60),
    color(245, 220, 70),
    color(80, 200, 120)
  };
  
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      float bx = margin + c * brickW + brickW / 2;
      float by = 60 + r * (brickH + 4);
      bricks.add(new Brick(bx, by, brickW - 4, brickH, rowColors[r]));
    }
  }
}

void draw() {
  background(25);
  
  fill(230);
  textSize(16);
  textAlign(LEFT, TOP);
  text("Points: " + score, 15, 12);
  textAlign(RIGHT, TOP);
  text("Lives: " + lives, width - 15, 12);
  
  for (int i = 0; i < bricks.size(); i++) {
    bricks.get(i).display();
  }
  paddle.display();
  ps.update();
  ps.display();
  
  if (gameOver || gameWon) {
    fill(255);
    textAlign(CENTER, CENTER);
    textSize(32);
    if (gameWon) text("GAME WON!", width / 2, height / 2);
    else text("GAME OVER!", width / 2, height / 2);
    textSize(16);
    text("Klikni misem za nov igru", width / 2, height / 2 + 28);
    return;
  }
  
  paddle.update();
  b.update();
  b.display();
  
  if (paddle.ballCollision(b) && b.vy > 0) {
    b.bounceOffPaddle(paddle);
  }
  
  for (int i = bricks.size() - 1; i >= 0; i--) {
    Brick br = bricks.get(i);
    if (br.ballCollision(b)) {
      b.bounceOffBrick(br);
      ps.burst(br.x, br.y, 25, br.brickColor);
      bricks.remove(i);
      score += 10;
      break;
    }
  }
  
  if (b.y - b.size / 2 > height) {
    lives--;
    if (lives <= 0) gameOver = true;
    else b.reset();
  }
  
  if (bricks.size() == 0) gameWon = true;
}

void mousePressed() {
  if (gameOver || gameWon) {
    startNewGame();
  }
} 

class Paddle {
  float x;
  float y;
  float w;
  float h;
  color paddleColor;
  
  Paddle(float _x, float _y, float _w, float _h, color _paddleColor) {
    x = _x;
    y = _y;
    w = _w;
    h = _h;
    paddleColor = _paddleColor;
  }
  
  void update() {
    x = constrain(mouseX, w / 2, width - w / 2);
  }
  
  void display() {
    rectMode(CENTER);
    noStroke();
    fill(paddleColor);
    rect(x, y, w, h, 5);
  }
  
  boolean ballCollision(Ball b) {
    float r = b.size / 2;
    return abs(b.x - x) <= w / 2 + r && abs(b.y - y) <= h / 2 + r;
  }
}

class Brick {
  float x;
  float y;
  float w;
  float h;
  color brickColor;
  
  Brick(float _x, float _y, float _w, float _h, color _brickColor) {
    x = _x;
    y = _y;
    w = _w;
    h = _h;
    brickColor = _brickColor;
  }
  
  void display() {
    rectMode(CENTER);
    noStroke();
    fill(brickColor);
    rect(x, y, w, h, 5);
  }
  
  boolean ballCollision(Ball b) {
    float r = b.size / 2;
    return abs(b.x - x) <= w / 2 + r && abs(b.y - y) <= h / 2 + r;
  }
}

class Ball extends Circle {
  float vx;
  float vy;
  
  Ball(float _x, float _y, float _size, color _color) {
    super(_x, _y, _size, _color);
    reset();
  }
  
  void reset() {
    x = width / 2;
    y = height / 2;
    vx = random(-3, 3);
    if (abs(vx) < 1.5) vx = 2.5;
    vy = -4;
  }
  
  void update() {
    x += vx;
    y += vy;
    
    float r = size / 2;
    if (x - r < 0) {
      x = r;
      vx *= -1;
    } else if (x + r > width) {
      x = width - r;
      vx *= -1;
    }
    
    if (y - r < 0) {
      y = r;
      vy *= -1;
    }
  }
  
  void bounceOffPaddle(Paddle p) {
    y = p.y - p.h / 2 - size / 2;
    vy *= -1;
    vx = (x - p.x) * 0.12;
  }
  
  void bounceOffBrick(Brick b) {
    float dx = abs(x - b.x) - b.w / 2;
    float dy = abs(y - b.y) - b.h / 2;
    if (dx > dy) vx *= -1;
    else vy *= -1;
  }
}
