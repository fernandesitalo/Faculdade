class ShowQuestion{
  private float posX;
  private float posY;
  private float posZ;
  private float speedX;
  private float speedY;
  
  ShowQuestion(){
    posX = random(width);
    posY = 0;
    posZ = random(-600, 200);
    speedX = random(-1, 5);
    speedY = random(3, 10);
  }
  
  void renderDisplay(){    
    pushMatrix();
      fill(255);
      textSize(50);
      text("?", posX, posY, posZ);
      posX += speedX;
      posY += speedY;   
    popMatrix();
  }
}
ArrayList<ShowQuestion> querys = new ArrayList();


class base {
  float px,py,prop;  
  base(int px, int py, int prop){
    this.px = px;
    this.py = py;
    this.prop = prop;
  }
}


class Head extends base{
  Head(int px, int py, int prop){
    super(px,py,prop);
  }
  void show(){
    fill(250,250,0);
    stroke(0);
    strokeWeight(1);
    ellipse(this.px, this.py, prop , prop);
  }
}


class Eye extends base{
  Eye(int px, int py, int prop){
    super(px,py,prop);
  }
  void show(){
    fill(70,60,20);
    noStroke();
    ellipse(this.px - prop * 0.2, this.py - prop * 0.1 , prop * 0.17, prop * 0.25);
    ellipse(this.px + prop * 0.2, this.py - prop * 0.1 , prop * 0.17, prop * 0.25);
  }
}

class Mouth extends base {
  
  float offset, delta;
  int stopt;
  
  Mouth(int px, int py, int prop){
    super(px,py,prop);
    this.offset = 0;
    this.delta = 0.35;
    this.stopt = 0;
  }
  
  void show(){
    fill(250,250,0);
    float  yy = this.py + prop * 0.2;
    float deltay2 = this.py + prop * 0.2 + offset; // aumenta
    float deltay1 = this.py + prop * 0.2; // diminui
    stroke(70,60,20);
    strokeWeight(prop*0.06);
    strokeCap(SQUARE);
    bezier(this.px - prop * 0.2, yy,   /// ancora 1
        this.px - prop * 0.05  , deltay1,    // controle 1
        this.px + prop * 0.18   , yy , // ancora 2
        this.px + prop * 0.2  , deltay2 ); // controle 2
  }
  
  void update(){
    if((offset > 30 || offset < 0) && stopt != 200){
      stopt += 1;
      return;  
    }
    stopt = 0;
    if(offset > 30 || offset < 0) {
      delta *= -1;
    }
    offset += delta;
  }
}


class Eyebrow extends base {  
  float offset, delta;
  int stopt;
  
  Eyebrow(int px, int py, int prop){
    super(px,py,prop);
    this.offset = 0;
    this.delta = 0.45;
    this.stopt = 10;
  }
  void show(){
    fill(250,250,0);
    stroke(70,60,20);
    strokeWeight(prop * 0.06);
    strokeCap(SQUARE);
    float yy = this.py - prop * 0.28;
    arc(this.px - prop * 0.2,yy, prop * 0.27, prop * 0.2, PI + PI/8, TWO_PI  - PI/4.5); // esquerda
    arc(this.px + prop * 0.2,yy  + offset , prop * 0.27, prop * 0.2, PI + PI/4.5, TWO_PI  - PI/8);  // direita
  }
  
    
  void update(){
    if((offset > 40 || offset < 0) && stopt != 200){
      stopt += 1;
      return;  
    }
    stopt = 0;
    if(offset > 40 || offset < 0) {
      delta *= -1;
    }
    offset += delta;
  }
}



class Hand{
  int px,py, prop;
  float offset, delta;
  int stopt;
  
  float xf,yf;
  float curx,cury;

  Hand(int px, int py, int prop){
    this.px = px;
    this.py = py;
    this.prop = prop;
    this.offset = 0;
    this.delta = 0.8;
    this.stopt = 10;
    
    this.xf = this.px - this.px*0.2;
    this.yf = this.py + this.py*0.45;
    this.curx = xf;
    this.cury = 500; 
  }
 
  void show(){
      pushMatrix();
      translate(curx,cury - offset);
      rotate(-PI/10);
      strokeCap(ROUND);
      stroke(255,205,0);
      float ll = prop * 0.06;
      strokeWeight(ll);
      int yy = 0, xx = 0;
      line(xx,yy,xx+100,yy);
      yy += ll-2;
      line(xx,yy,xx+45,yy);
      yy += ll-2;
      line(xx,yy,xx+45,yy);      
      yy += ll-2;
      line(xx,yy,xx+45,yy);
      line(xx,yy, 0,-25);
      strokeCap(SQUARE);
      xx -= prop * 0.065 ;
      stroke(0);
      line(xx,yy+5, xx,0);
      xx -= ll-2;
      line(xx,yy+5, xx,0);
      popMatrix();
  } 
  
  void update() {
    if((cury- offset < yf || cury - offset > 500) && stopt != 200){
      stopt+=1;
      return;
    } 
    stopt = 0;
    if(cury - offset < yf || cury - offset > 500){
      delta *= -1;
    } 
    offset += delta;
  }

}



class Emoji{
  Head head;
  Eye eye;
  Eyebrow eyebrow;
  Mouth mouth;
  Hand hand;
  
  Emoji(int px, int py, int prop){
    this.head = new Head(px,py,prop);
    this.eye = new Eye(px,py,prop);
    this.eyebrow = new Eyebrow(px,py,prop);
    this.mouth = new Mouth(px,py,prop);
    this.hand = new Hand(px,py,prop);
  }
  
  void show(){
    head.show();
    
    eyebrow.show();
    eyebrow.update();
    
    eye.show();
    
    mouth.show();
    mouth.update();
    
    hand.show();
    hand.update();
  }
}

Emoji e = new Emoji(300,300,300);
Emoji k = new Emoji(100,100,100);
 
void setup(){
  background(0);
  size(600, 600);
  for (int i=0; i < 40; i++){
    querys.add(new ShowQuestion());
  }
  delay(1000);
}


void efeito(){
  for (int i=0; i<querys.size(); i++){
    querys.get(i).renderDisplay();
    if (querys.get(i).posY > height){
      querys.remove(i);
      i--;
      querys.add(new ShowQuestion());
    }
  }
}


void draw(){
  background(100,100,100);
  efeito();
  e.show(); 
}
