//7.1 - PONTOS E LINHAS

const double EPS = 1e-10;


//#############################################################################
struct Point {
    double x, y, z;

    Point() { x = y = 0; }
    Point(double _x, double _y) : x(_x), y(_y) {}
    Point(double _x, double _y, double _z) : x(_x), y(_y), z(_z) {}

    bool operator < (const Point &other) const {
        if (fabs(x - other.x) > EPS)
            return x < other.x;
        return y < other.y;
    }

    bool operator == (Point &other) {
        return (fabs(x - other.x) < EPS && fabs(y - other.y) < EPS);
    }

    bool operator != (Point &other) {
        return (fabs(x - other.x) > EPS || fabs(y - other.y) > EPS);
    }

    inline Point operator - (Point p) {
        return Point(x - p.x, y - p.y);
    }

    inline Point operator + (Point p) {
        return Point(x + p.x, y + p.y);
    }

    Point operator *(const double &m) const { return Point(m * x, m * y); }
    Point operator /(const double &m) const { return Point(x / m, y / m); }
    // Dot Product
    double operator *(const Point &o) const { return x * o.x + y * o.y; }
    // Cross Product
    double operator ^(const Point &o) const { return x * o.y - y * o.x; }
};

//Calcula a distancia entre dois pontos
double dist(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

//Calcula a média de dois pontos
Point media(Point a, Point b) {
    return Point((a.x + b.x) / 2.0, (a.y + b.y) / 2.0);
}

//retorna o angulo em rad
double arg(Point p) {return atan2(p.y, p.x);}

//Converte graus para radiando
double degToRad(double graus) {
    return (graus * PI) / 180.0;
}

//Rotanciona um ponto
Point rotate(Point p, double graus) {
    double rad = degToRad(graus);
    return Point(p.x * cos(rad) - p.y * sin(rad),
                 p.x * sin(rad) + p.y * cos(rad));
}
struct LineSegment {
    double a, b, c;
    Point p1, p2;

    LineSegment() {	a = b = c = 0; }
    LineSegment(Point _p1, Point _p2) : p1(_p1), p2(_p2) {
        pointsToLine(p1, p2);
    }

    void pointsToLine(Point p1, Point p2) {
        //se os Xs são iguais então a reta é vertical
        if (fabs(p1.x - p2.x) < EPS) {
            a = 1.0; b = 0.0; c = -p1.x;  // x = p1.x
        } else {
            a = -(double) (p1.y - p2.y) / (p1.x - p2.x);
            b = 1.0;
            c = -(double) (a * p1.x) - p1.y;
        }
    }

};

//Verifica se dois segmentos de linhas são paralelas
bool areParallel(LineSegment l1, LineSegment l2) {
    return (fabs(l1.a - l2.a) < EPS) && (fabs(l1.b - l2.b) < EPS);
}

//Verifica se dois segmentos de linhas são iguais
bool areSame(LineSegment l1, LineSegment l2) {
    return areParallel(l1, l2) && (fabs(l1.c - l2.c) < EPS);
}

//Calcula o ponto de interceção entre dois segmentos de linhas
//IMPORTANTE: Se o valor de b for diferente de 0 ou 1 tem de acrescenta-lo no calculo;
bool areIntersect(LineSegment l1, LineSegment l2, Point &p) {
    if (areParallel(l1, l2)) return false;

    // solve system of 2 linear algebraic equations with 2 unknowns
    p.x = (l2.b * l1.c - l1.b * l2.c) / (l2.a * l1.b - l1.a * l2.b);

    if (fabs(l1.b) > EPS)
        p.y = -(l1.a * p.x + l1.c);
    else
        p.y = -(l2.a * p.x + l2.c);

    return true;
}

//Dados dois segmentos de reta pararelas, com seus pontos colineares, verificar
// se os segmentos tem pontos em comum
bool isItercecaoParalela(LineSegment l1, LineSegment l2) {
    if (l1.p1.x == l1.p2.x && l1.p2.x == l2.p1.x && l2.p1.x == l2.p2.x) {

        if (l1.p2.y < l1.p1.y) swap(l1.p2.y, l1.p1.y);
        if (l2.p2.y < l2.p1.y) swap(l2.p2.y, l2.p1.y);

        if (l2.p1.y < l1.p1.y) swap(l1, l2);

        return (l2.p1.y >= l1.p1.y && l2.p1.y <= l1.p2.y);

    } else if (l1.p1.y == l1.p2.y && l1.p2.y == l2.p1.y && l2.p1.y == l2.p2.y) {

        if (l1.p2.x < l1.p1.x) swap(l1.p2.x, l1.p1.x);
        if (l2.p2.x < l2.p1.x) swap(l2.p2.x, l2.p1.x);

        if (l2.p1.x < l1.p1.x) swap(l1, l2);

        return (l2.p1.x >= l1.p1.x && l2.p1.x <= l1.p2.x);

    }

    return false;
}

/* Given a, b and c are collinear, is c on the segment formed between a and b? */
bool isOnSegment(Point a, Point b, Point c)
{
    return fabs(dist(a, c) + dist(c, b) - dist(a, b)) < EPS;
    /*
    if (dist(p1, p3) - EPS <= dist(p1, p2)
        && dist(p2, p3) - EPS <= dist(p1, p2))
        return true;

    return false;*/
}

struct Line { double a, b, c; };

//Calcula a linha que passa por p1 e p2
Line pointsToLine(Point p1, Point p2) {
    //se os Xs sÃ£o iguais entÃ£o a reta Ã© vertical
    Line l;

    if (fabs(p1.x - p2.x) < EPS) {
        l.a = 1.0; l.b = 0.0; l.c = -p1.x;  // x = p1.x
    } else {
        l.a = -(double) (p1.y - p2.y) / (p1.x - p2.x);
        l.b = 1.0;
        l.c = -(double) (l.a * p1.x) - p1.y;
    }

    return l;
}

//Verifica se duas linhas são paralelas
bool areParallel(Line l1, Line l2) {
    return (fabs(l1.a - l2.a) < EPS) && (fabs(l1.b - l2.b) < EPS);
}

//Verifica se dois segmentos de linhas são iguais
bool areSame(Line l1, Line l2) {
    return (fabs(l1.c - l2.c) < EPS);
}

//Calcula o ponto de interceção entre duas linhas
Point areIntersect1(Line l1, Line l2) {
    Point p;

    // solve system of 2 linear algebraic equations with 2 unknowns
    p.x = (l2.b * l1.c - l1.b * l2.c) / (l2.a * l1.b - l1.a * l2.b);

    if (fabs(l1.b) > EPS)
        p.y = -(l1.a * p.x + l1.c);
    else
        p.y = -(l2.a * p.x + l2.c);

    return p;
}

//Calcula o ponto de interceção entre duas linhas
Point areIntersect2(Line l1, Line l2) {
    Point p;

    // solve system of 2 linear algebraic equations with 2 unknowns
    //Essa é a mesma interceção da função areIntersect, apenas considerando que b poderá diferente de 0 e 1.
    p.x = (l1.b * l2.c - l2.b * l1.c) / (l2.a * l1.b - l1.a * l2.b);
    p.y = (l2.c - (l2.a * p.x)) / l2.b;

    return p;
}

// line segment p-q intersect with line A-B.
Point lineIntersectSeg(Point p, Point q, Point A, Point B) {
    double a = B.y - A.y;
    double b = A.x - B.x;
    double c = B.x * A.y - A.x * B.y;
    double u = fabs(a * p.x + b * p.y + c);
    double v = fabs(a * q.x + b * q.y + c);
    return Point((p.x * v + q.x * u) / (u+v), (p.y * v + q.y * u) / (u+v));
}

/*Retorna uma linha perpendicular a linha definida por ab e
 que passa por (a + b) / 2*/
inline Line getPerpendicularLine(Point a, Point b)
{
    double m;
    Line l;
    Point ab = Point((a.x + b.x) / 2.0, (a.y + b.y) / 2.0);

    if (fabs(b.y - a.y) < EPS) {
        l.a = 1;
        l.b = 0;
        l.c = -ab.x;
    } else if (fabs(b.x - a.x) < EPS) {
        l.a = 0;
        l.b = 1;
        l.c = -ab.y;
    } else {
        m = -(b.x - a.x) / (b.y - a.y);
        l.a = -m;
        l.b = 1;
        l.c = -ab.y + m * ab.x;
    }

    return l;
}

//Vetor matematico
struct Vetor {
    double x, y;

    Vetor() : x(0), y(0) {}
    Vetor(double _x, double _y) : x(_x), y(_y) { }
    Vetor(Point p) : x(p.x), y(p.y) { }

    Point toPoint() { return Point(x, y); }
};

//Converte dois pontos para vetor
Vetor toVetor(Point a, Point b) {
    return Vetor(b.x - a.x, b.y - a.y);
}

//Produto misto entre os vetores, retorna a area do paralelogramo formado por a e b
double cross(Vetor a, Vetor b) {
    return a.x * b.y - a.y * b.x;
}

//Verifica se o ponto r está do lado "esquerdo" da reta p, q
bool ccw(Point p, Point q, Point r) {
    return cross(toVetor(p, q), toVetor(p, r)) > 0;
}

//Retorna true se o ponto r estiver na mesma linha que pq
bool collinear(Point p, Point q, Point r) {
    return fabs(cross(toVetor(p, q), toVetor(p, r))) < EPS;
}

//Muda a scale para *s
Vetor scaleInVector(Vetor v, double s) {
    return Vetor(v.x * s, v.y * s);
}

//Mover o ponto de acordo com o vetor
Point translatePoint(Point p, Vetor v) {
    return Point(p.x + v.x, p.y + v.y);
}

// Faz o produto escal de dois vetores
double produtoEscalar(Vetor a, Vetor b) {
    return (a.x * b.x + a.y * b.y);
}

double normaVetor(Vetor v) {
    return v.x * v.x + v.y * v.y;
}

//Verifica se dois vetores são paralelos
inline bool parallel(Vetor a, Vetor b){
    return cross(a, b) == 0;
}

// returns angle aob in rad
double angle(Point a, Point o, Point b) {
    Vetor oa = toVetor(o, a), ob = toVetor(o, b);
    return acos(produtoEscalar(oa, ob) / sqrt(normaVetor(oa) * normaVetor(ob)));
}

//calcula a minima distancia entre uma linha (defina por a e b) e um ponto p.
//Para isso, calculo c e depois a distancia entre p e c.
double distToLine(Point p, Point a, Point b, Point &c) {

    //Faz uma projeção de ap sobre ab para achar o ponto c.
    Vetor ap = toVetor(a, p);
    Vetor ab = toVetor(a, b);

    double u = produtoEscalar(ap, ab) / normaVetor(ab);
    c = translatePoint(a, scaleInVector(ab, u));

    return dist(p, c);
}

//Nessa caso o ponto não pode está fora dos limites do segmento.
double distToLineSegment(Point p, Point a, Point b, Point &c) {

    //Faz uma projeção de ap sobre ab para achar o ponto c.
    Vetor ap = toVetor(a, p);
    Vetor ab = toVetor(a, b);

    double u = produtoEscalar(ap, ab) / normaVetor(ab);
    if (u < 0.0) {
        c = Point(a.x, a.y);
        return dist(p, a);
    }

    if (u > 1.0) {
        c = Point(b.x, b.y); // closer to b
        return dist(p, b);
    }

    return distToLine(p, a, b, c);
}

Point pivot(0, 0);

//Ordenação por angulo
bool angleCmp(Point a, Point b) { // angle-sorting function
    if (collinear(pivot, a, b)) // special case
        return dist(pivot, a) < dist(pivot, b); // check which one is closer
    double d1x = a.x - pivot.x, d1y = a.y - pivot.y;
    double d2x = b.x - pivot.x, d2y = b.y - pivot.y;
    return (atan2(d1y, d1x) - atan2(d2y, d2x)) < 0;
} // compare two angles

//Retorna o quadrante do ponto
int quadrant(const Point &p) {
    if (cmp(p.x) == 0 && cmp(p.y) == 0) return 5;
    if (cmp(p.y) == 1) {
        if (cmp(p.x) == 1) return 1;
        return 2;
    }
    if (cmp(p.y) == 0) {
        if (cmp(p.x) == 1 || cmp(p.x) == 0) return 1;
        return 3;
    }
    if (cmp(p.x) == -1) return 3;
    return 4;
}

//#############################################################################

















//7.2 - CIRCULOS
//#############################################################################
/*Calcula o comprimento do circulo*/
double comprimento(double r) { return (2 * PI * r); }

/*Calcula a area do circulo*/
double area(double r) { return (PI * r * r); }

/*Dada um raio e um angulo calculo o comprimento do arco*/
double comprimentoArco(double r, float alfa)
{
    return ((alfa / 360.0) * comprimento(r));
}

/*Calcula o tamanho da conta entre dois pontos sobre o circulo, dado um angulo*/
double lengthCorda(double r, float alfa)
{
    return sqrt(2 * r * r * (1 - cos(degToRad(alfa))));
}

/*Area do setor do circulo*/
double areaSetor(double r, float alfa)
{
    return ((alfa / 360.0) * area(r));
}

/*Area do segmento do circulo (até a corda)*/
double areaCircleSegment(double r, float alfa)
{
    return (areaSetor(r, alfa) - ((r * r * sin(degToRad(alfa))) / 2.0));
}

/*Retorna a area do triangulo da origem até a corda*/
inline double areaTringuloAteCorda(double r, double alfa)
{
    return ((r * r * sin(degToRad(alfa))) / 2.0);
}

//Calcula a area de uma elipse
double areaElipse(double a, double b)
{
    return PI * a * b;
}

//Dado a area e a quantidade de lado de um poligono, calcula-se o raio
double raioFromPoligono(double area, int n)
{
    return (sqrt((2 * area / n) / sin(degToRad(360.0 / n) )));
}

/*Dado um circulo e um ponto, verifica se o ponto está dentro (0),
* encima (1) ou fora (2) do circulo*/
int insideCircle(Point p, Point c, double r)
{
    double dx = p.x - c.x, dy = p.y - c.y;
    double result  = ((dx * dx) + (dy * dy)) - (r * r);
    return (fabs(result) < EPS)? 1 : result > 0 ? 2 : 0;
}

//Verifica se o ponto p pertence ao circulo
bool inCircle(Point p, Point c, double r) {
    double dx = p.x - c.x;
    double dy = p.y - c.y;
    double Euc = dx * dx + dy * dy;
    double rSq = r * r;

    return (Euc <= rSq + EPS);
}

/* Dados dois pontos (p1 e p2) sobre um circulo e o raio do mesmo,
* encontra (se existir) dois centros para este circulo.
*/
bool circle2PtsRad(Point p1, Point p2, double r, Point &c) {
    double dist_c2ab = sqrt(r*r-dist(p1, p2)*dist(p1, p2)/4);
    if (p1.x == p2.x) {
        c.y = (p1.y+p2.y)/2;
        c.x = p1.x + dist_c2ab;
        return true;
    }

    double d2 = (p1.x - p2.x) * (p1.x - p2.x) +
            (p1.y - p2.y) * (p1.y - p2.y);
    double det = r * r / d2 - 0.25;
    if (det < 0.0) return false;
    double h = sqrt(det);
    c.x = (p1.x + p2.x) * 0.5 + (p1.y - p2.y) * h;
    c.y = (p1.y + p2.y) * 0.5 + (p2.x - p1.x) * h;

    return true;
} // Para achar o outro centro, basta inverter p1 e p2

//Calcula o circulo com raio minimo que contém todos os pontos
typedef pair<Point, double> circle;
Point circumcenter(Point p, Point q, Point r);
circle spanning_circle(vector<Point> &T){
    int n = T.size();
    random_shuffle(T.begin(), T.end());
    circle C(Point(), -INF);
    for(int i = 0; i < n; i++)
        if (!inCircle(T[i], C.first, C.second)) {
            C = circle(T[i], 0);
            for(int j = 0; j < i; j++)
                if (!inCircle(T[j], C.first, C.second)) {
                    C = circle((T[i] + T[j] ) / 2, normaVetor(Vetor(T[i] - T[j])) / 2.0);
                    for(int k = 0; k < j; k++)
                        if(!inCircle(T[k], C.first, C.second)) {
                            Point o = circumcenter(T[i], T[j], T[k]);
                            C = circle(o, normaVetor(Vetor(o - T[k])));
                        }
                }
        }
    return C;
}
//#############################################################################


















//7.3 - TRIANGULOS
//#############################################################################

/*Verifica se e um triangulo*/
inline bool isTriangule(double a, double b, double c)
{
    return cmp(a + b, c) == 1 && cmp(a + c, b) == 1 && cmp(b + c, a) == 1;
    //return (a + b > c) && (a + c > b) && (b + c > a);
}

/*calcula o perimetro de um triangulo*/
inline double perimetro(double a, double b, double c)
{
    return (a + b + c);
}

/*Calcula o semi-perimetro de um triangulo*/
inline double semiPerimetro(double a, double b, double c)
{
    return perimetro(a, b, c) / 2.0;
}

//Dados 3 pontos, calcula a area do triangulo
inline double areaTriangulo(Point a, Point b, Point c) {
    return fabs(0.5 * ((a.x * b.y + a.y * c.x + b.x * c.y) - (c.x * b.y + c.y * a.x + b.x * a.y)));
}

/*Calcula a area de um triangulo pela base e pela altura*/
inline double areaTriangulo(double b, double h)
{
    return (0.5 * b * h);
}

/*Calcula a area de um triangulo pelos valores dos seus lados - FORMULA HERON*/
inline double areaTriangulo(double a, double b, double c)
{
    double s = semiPerimetro(a, b, c);
    return sqrt(s * (s - a) * (s - b) * (s - c));
    //return sqrt(s) * sqrt(s - a) * sqrt(s - b) * sqrt(s - c); // para numeros absurdamente grande
}

/*Retorna a area (Com sinal) do parelologramo formado
pelo vetores p3p1 e p3p2 usando o produto misto*/
inline double areaComSinal(Point p1, Point p2, Point p3)
{
    return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
}

/*Verifica se o ponto p esta dentro do triangulo abc - Essa não passou no UVa*/
inline bool pointInTriangle(Point p, Point a, Point b, Point c)
{
    bool result = areaComSinal(p, b, c) < 0.0f;
    return ((areaComSinal(p, a, b) < 0.0f) == result) && (result == (areaComSinal(p, c, a) < 0.0f));
}

/*Verifica se o ponto p esta dentro do triangulo abc - Essa passou no UVa*/
inline bool inTriangule(Point p, Point a, Point b, Point c)
{
    return (fabs(areaTriangulo(a, b, c) -
                 (areaTriangulo(a, b, p) +
                  areaTriangulo(a, p, c) +
                  areaTriangulo(p, b, c))) <= EPS);
}

/*dados os comprimento de 3 lados de um triangulo (a, b, c), retorna
o angulo acb (LEI DOS COSSENOS = c^2 = a^2 + b^2 - 2 * a * b * cos(alfa) */
inline double angle(double a, double b, double c)
{
    return acos((a * a + b * b - c * c) / (2.0 * a * b));;
}

/*Dados dois lados (a e b) e o angulo entre eles (em graus), calcula o
valor do terceiro lado (LEI DOS COSSENOS = c^2 = a^2 + b^2 - 2 * a * b * cos(alfa))*/
inline double comprimentoLado(double a, double b, double alfa)
{
    return sqrt(a * a + b * b - 2 * a * b * cos(degToRad(alfa)));
}

/*Retorna o tipo de triangulo (pelo angulo)
    0 : retangulo
   -1 : acutangulo
    1 : obtusangulo*/
inline short tipoTrianguloPorAngulo(double &a, double &b, double &c)
{
    //if (!isTriangule(a, b, c)) return -2;

    if (a < b) swap(a, b);
    if (a < c) swap(a, c);

    return cmp(a * a, b * b + c * c);
}

/*Retorna o tipo de triangulo (pelo lado)
   -1 : invalido
    0 : equilatero
    1 : isoceles
    2 : escaleno*/
inline short tipoTrianguloPorLado(double a, double b, double c)
{
    if (!isTriangule(a, b, c)) return -1;
    return ((a == b && b == c)? 0 :  (a != b && b != c && a != c)? 2 : 1);
}

/*
* Returns the circumcenter of the triangle formed by the given points.
* If the points are collinear returs shit.
*/
Point circumcenter(Point p, Point q, Point r) {
    Point a = p-r, b = q-r, c = Point(a * (p + r) /2, b * (q+r) /2);
    return Point(c ^ Point(a.y, b.y), Point(a.x, b.x) ^ c ) / (a ^ b);
}
/*OBS.: dados (a, b, c) tal que a^2 = b^2 + c^2, entao (k * a)^2 = (k * b)^2 + (k * c)^2,
para qualquer k inteiro*/
//#############################################################################















//7.4 - CIRCULOS + TRIANGULOS
//#############################################################################

/*Calcula o raio do circulo circuscrito a um triangulo*/
inline double rCircleCircum(double ab, double bc, double ca)
{
    return ab * bc * ca / (4.0 * areaTriangulo(ab, bc, ca));
}

/*Calcula o raio do circulo circuscrito a um triangulo*/
inline double rCircleCircum(Point a, Point b, Point c)
{
    return rCircleCircum(dist(a, b), dist(b, c), dist(a, c));
}

/*Dado o valor de um lado do triangulo e o angulo oposto (em rad), calculo
o valor do radio do trinagulo circucrito (LEI DOS SENOS = (a / (sin(alfa)) =
(b / (sin(beta)) = (c / (sin(gama)) = 2 * R */
inline double rCircleCircum(double a, double alfa)
{
    return (a / (2 * sin(degToRad(alfa))));
}

/*Calcula o centro e o raio do circulo circuscrito em um triangulo*/
inline bool getCircleCircum(Point a, Point b, Point c, Point &ctr, double &r) {
    r = rCircleCircum(a, b, c);

    if (fabs(r) < EPS) return false;

    ctr = areIntersect1(getPerpendicularLine(a, b), getPerpendicularLine(a, c));

    return true;
}

/*Calcula o raio do circlo inscrito a um triangulo*/
inline double rCircleInscrito(double ab, double bc, double ba)
{
    return areaTriangulo(ab, bc, ba) / semiPerimetro(ab, bc, ba);
}

/*Calcula o raio do circlo inscrito a um triangulo*/
inline double rCircleInscrito(Point a, Point b, Point c)
{
    return rCircleInscrito(dist(a, b), dist(b, c), dist(c, a));
}

/*Calcula o centro e o raio do circulo inscrito em um triangulo*/
inline bool getCircleInscrito(Point a, Point b, Point c, Point &ctr, double &r) {
    r = rCircleInscrito(a, b, c);
    if (fabs(r) < EPS) return false;

    Line l1, l2;
    Point p;
    double ratio;

    ratio = dist(a, b) / dist(a, c);
    p = translatePoint(b, scaleInVector(toVetor(b, c), ratio / (1 + ratio)));
    l1 = pointsToLine(a, p);

    ratio = dist(b, a) / dist(b, c);
    p = translatePoint(a, scaleInVector(toVetor(a, c), ratio / (1 + ratio)));
    l2 = pointsToLine(b, p);

    ctr = areIntersect1(l1, l2);
    return true;
}

//#############################################################################













//7.5 - Quadrilateros
//#############################################################################

//Area do retangulo
inline double areaQuadrilatero(double h, double w)
{
    return (h * w);
}

//Perimetro retangulo
inline double perimetroQuadrilatero(double h, double w)
{
    return 2 * (h + w);
}

//Area do trapezio
inline double areaTrapezio(double h, double w1, double w2)
{
    return 0.5 * (w1 + w2) * h;
}

//Area do losangulo
inline double areaKite(double d1, double d2)
{
    return 0.5 * d1 * d2;
}

/*
    Retangulo: pair<Point, Point>
        first: ponto inferior esquerdo
        second: ponto superior direito

    Retorna true se o retangulo r1 e r2 tiverem area em comum. c representa a area em comum
*/
inline bool quadrilateroIntercecao(pair<Point, Point> r1, pair<Point, Point> r2, pair<Point, Point> &c)
{
    /*
    x1 = q1.first.x
    y1 = q1.first.y
    x2 = q1.second.x
    y2 = q1.second.y
    x3 = q2.first.x
    y3 = q2.first.y
    x4 = q2.second.x
    y4 = q2.second.y
    */
    double maxX = max(r1.first.x, r2.first.x);
    double minX = min(r1.second.x, r2.second.x);
    double maxY = max(r1.first.y, r2.first.y);
    double minY = min(r1.second.y, r2.second.y);

    if (maxX >= minX || minY <= maxY)
        return false;

    c = make_pair(Point(maxX, maxY), Point(minX, minY));
    return true;
}

/*
    Retangulo: pair<Point, Point>
        first: ponto inferior esquerdo
        second: ponto superior direito
		
Verifica se um ponto pertence ao retangulo*/
inline bool inRetangulo(pair<Point, Point> r, Point p)
{
    return ((p.x > r.first.x && p.x < r.second.x) &&
            (p.y > r.second.y && p.y < r.first.y));
}

/** Is c inside the rectangle formed by left-top a and right-bottom b? */
bool isInsideRectangle(Point a, Point b, Point c)
{
    return (c.x <= max(a.x, b.x)
            && c.x >= min(a.x, b.x)
            && c.y <= max(a.y, b.y)
            && c.y >= min(a.y, b.y));
}

//Dado um poligono de 4 lados, verifica qual o tipo desse poligono
vector<Point> ptos(4);
inline  bool compare(Point a, Point b) {
    Vetor v1 = toVetor(ptos[0], a);
    Vetor v2 = toVetor(ptos[0], b);

    return atan2(v1.y, v1.x) < atan2(v2.y, v2.x);
}

void tipoQuadrilatero() {
    sort(ptos.begin(), ptos.end());
    sort(ptos.begin() + 1, ptos.end(), compare);

    bool isReto = produtoEscalar(toVetor(ptos[0], ptos[3]), toVetor(ptos[0], ptos[1])) == 0;
    int d[4];
    for (int i = 0; i < 4; ++i)
        d[i] = dist(ptos[i], ptos[(i + 1) % 4]);

    if (d[0] == d[1] && d[1] == d[2] && d[2] == d[3])
        if (isReto) printf("Square\n");
        else printf("Rhombus\n");
    else if (d[0] == d[2] && d[1] == d[3])
        if (isReto) printf("Rectangle\n");
        else printf("Parallelogram\n");
    else if (parallel(toVetor(ptos[0], ptos[1]), toVetor(ptos[3], ptos[2])) ||
             parallel(toVetor(ptos[0], ptos[3]), toVetor(ptos[1], ptos[2])))
        printf("Trapezium\n");
    else printf("Ordinary Quadrilateral\n");
}

//Verifica se dois circulos podem ser colocados em um quadrado
inline bool circuloInQuadrado(int c, int l, int r1, int r2)
{
    int d = r1 + r2;


    if (min(c, l) < 2 * max(r1, r2)) return false;
    else if (min(c, l) > 2 * d) return true;

    int b = min(c, l) - d;
    if (sqrt(d * d - b * b) + d <= max(c, l)) return true;

    return false;
}
//#############################################################################
















//7.6 - Box (3D)
//#############################################################################
struct Box {
    Point p1, p2;

    inline double volume() {
        return (p2.x - p1.x) * (p2.y - p1.y) * (p2.z - p1.z);
    }
};

inline bool boxIntercection(Box b1, Box b2, Box &i)
{
    i.p1 = Point(max(b1.p1.x, b2.p1.x),
                 max(b1.p1.y, b2.p1.y),
                 max(b1.p1.z, b2.p1.z));

    i.p2 = Point(min(b1.p2.x, b2.p2.x),
                 min(b1.p2.y, b2.p2.y),
                 min(b1.p2.z, b2.p2.z));

    if (i.p2.x <= i.p1.x && i.p2.y <= i.p1.y && i.p2.z <= i.p1.z)
        return false;
    return true;
}
//#############################################################################















//7.7 - Poligonos
//#############################################################################

// returns the perimeter, which is the sum of Euclidian distances
// of consecutive line segments (polygon edges)
double perimeter(const vector<Point> &P) {
    double result = 0.0;
    for (int i = 0; i < (int)P.size()-1; i++) // remember that P[0] = P[n-1]
        result += dist(P[i], P[i+1]);
    return result;
}

// returns the area, which is half the determinant
double area(const vector<Point> &P) {
    double result = 0.0, x1, y1, x2, y2;
    for (int i = 0; i < (int)P.size()-1; i++) {
        x1 = P[i].x; x2 = P[i+1].x;
        y1 = P[i].y; y2 = P[i+1].y;
        result += (x1 * y2 - x2 * y1);
    }
    return fabs(result) / 2.0;
}

bool isConvex(const vector<Point> &P) { // returns true if all three
    int sz = (int)P.size(); // consecutive vertices of P form the same turns
    if (sz <= 3) return false; // a point/sz=2 or a line/sz=3 is not convex
    bool isLeft = ccw(P[0], P[1], P[2]); // remember one result
    for (int i = 1; i < sz-1; i++) // then compare with the others
        if (ccw(P[i], P[i+1], P[(i+2) == sz ? 1 : i+2]) != isLeft)
            return false; // different sign -> this polygon is concave
    return true;
}

// returns true if point p is in either convex/concave polygon P
bool inPolygon(Point pt, const vector<Point> &P) {
    if ((int)P.size() == 0) return false;
    double sum = 0; // assume the first vertex is equal to the last vertex
    for (int i = 0; i < (int)P.size()-1; i++) {
        if (ccw(pt, P[i], P[i+1]))
            sum += angle(P[i], pt, P[i+1]); // left turn/ccw
        else sum -= angle(P[i], pt, P[i+1]); } // right turn/cw
    return fabs(fabs(sum) - 2*PI) < EPS;
}


// cuts polygon Q along the line formed by point a -> point b
// (note: the last point must be the same as the first point)
vector<Point> cutPolygon(Point a, Point b, const vector<Point> &Q) {
    vector<Point> P;
    for (int i = 0; i < (int)Q.size(); i++) {
        double left1 = cross(toVetor(a, b), toVetor(a, Q[i])), left2 = 0;
        if (i != (int)Q.size()-1) left2 = cross(toVetor(a, b), toVetor(a, Q[i+1]));
        if (left1 > -EPS) P.push_back(Q[i]); // Q[i] is on the left of ab
        if (left1 * left2 < -EPS) // edge (Q[i], Q[i+1]) crosses line ab
            P.push_back(lineIntersectSeg(Q[i], Q[i+1], a, b));
    }
    if (!P.empty() && !(P.back() == P.front()))
        P.push_back(P.front()); // make P’s first point = P’s last point
    return P;
}

//Calcula a envoltura convexa no sentido ant-horario
vector<Point> CH1(vector<Point> P) { // the content of P may be reshuffled
    int i, j, n = (int)P.size();
    if (n < 3) {
        if (!(P[0] == P[n-1])) P.push_back(P[0]); // safeguard from corner case
        return P;
    } // special case, the CH is P itself
    // first, find P0 = point with lowest Y and if tie: rightmost X
    int P0 = 0;
    for (i = 1; i < n; i++)
        if (P[i].y < P[P0].y || (P[i].y == P[P0].y && P[i].x > P[P0].x))
            P0 = i;

    Point temp = P[0]; P[0] = P[P0]; P[P0] = temp; // swap P[P0] with P[0]
    // second, sort points by angle w.r.t. pivot P0
    pivot = P[0]; // use this global variable as reference
    sort(++P.begin(), P.end(), angleCmp); // we do not sort P[0]

    vector<Point> S;
    S.push_back(P[n-1]); S.push_back(P[0]); S.push_back(P[1]); // initial S
    i = 2; // then, we check the rest
    while (i < n) { // note: N must be >= 3 for this method to work
        j = (int)S.size()-1;
        if (ccw(S[j-1], S[j], P[i])) S.push_back(P[i++]); // left turn, accept
        else S.pop_back();
    } // or pop the top of S until we have a left turn

    return S;
}

//Calcula a envoltura convexa no sentido horario
vector<Point> CH2(vector<Point> P) {
    int i, N = (int)P.size();
    if (N < 3) {
        if (!(P[0] == P[N-1])) P.push_back(P[0]); // safeguard from corner case
        return P;
    } // special case, the CH is P itself
    // first, find P0 = point with lowest Y and if tie: rightmost X
    int P0 = 0;
    for (i = 1; i < N; i++)
        if (P[i].y  < P[P0].y ||
                (P[i].y == P[P0].y && P[i].x > P[P0].x))
            P0 = i;
    // swap selected vertex with P[0]
    Point temp = P[0]; P[0] = P[P0]; P[P0] = temp;

    // second, sort points by angle w.r.t. P0, skipping P[0]
    pivot = P[0]; // use this global variable as reference
    sort(++P.begin(), P.end(), angleCmp);

    // third, the ccw tests
    Point prev(0, 0), now(0, 0);
    stack<Point> S; S.push(P[N - 1]); S.push(P[0]); S.push(P[1]); // initial
    i = 2; // and start checking the rest
    while (i < N) { // note: N must be >= 3 for this method to work
        now = S.top();
        S.pop(); prev = S.top(); S.push(now); // get 2nd from top
        if (ccw(prev, now, P[i])) S.push(P[i++]); // left turn, ACC
        else S.pop(); // otherwise, pop until we have a left turn
    }

    vector<Point> ConvexHull; // from stack back to vector
    while (!S.empty()) { ConvexHull.push_back(S.top()); S.pop(); }
    return ConvexHull;
}

//Calcula a envoltura convexa, considerando também os pontos colineares
vector<Point> CH3(vector<Point> P) { // the content of P may be reshuffled
    int i, j, n = (int)P.size();
    if (n < 3) {
        if (!(P[0] == P[n-1])) P.push_back(P[0]); // safeguard from corner case
        return P;
    } // special case, the CH is P itself
    // first, find P0 = point with lowest Y and if tie: rightmost X
    int P0 = 0;
    for (i = 1; i < n; i++)
        if (P[i].y < P[P0].y || (P[i].y == P[P0].y && P[i].x > P[P0].x))
            P0 = i;

    Point temp = P[0]; P[0] = P[P0]; P[P0] = temp; // swap P[P0] with P[0]
    // second, sort points by angle w.r.t. pivot P0
    pivot = P[0]; // use this global variable as reference
    sort(++P.begin(), P.end(), angleCmp); // we do not sort P[0]

    vector<Point> S;
    Point p;
    bool chk = false;
    S.push_back(P[n-1]); S.push_back(P[0]); S.push_back(P[1]); // initial S
    i = 2; // then, we check the rest
    while (i < n) { // note: N must be >= 3 for this method to work
        j = (int)S.size()-1;
        if (ccw(S[j-1], S[j], P[i])) {
            if (chk && collinear(S[j], P[i], p)) S.push_back(p);
            S.push_back(P[i++]); // left turn, accept
            chk = false;
        } else {
            chk = true;
            p = S.back();
            S.pop_back();
        }
    } // or pop the top of S until we have a left turn

    return S;
}

//Dado um poligono, rotaciona as posições do vetor de tal modo que
//o primeiro ponto será aquele com menor x.
void rotateVector(vector<Point> &v) {
    v.erase(v.begin() + (int)v.size() - 1);

    vector<Point> v1(v.begin(), v.end());
    sort(v1.begin(), v1.end());

    int i = 0;
    while (v[i].x != v1[0].x || v[i].y != v1[0].y)
        i++;
    rotate(v.begin(), v.begin() + i, v.end());
}

//Calcula o poligono resultante da interceção de dois poligonos
vector<Point> polygonIntecection(vector<Point> &p1, vector<Point> &p2) {
    vector<Point> vet;
    Point p;
    int i, j;

    for (i = 0; i < (int)p1.size() - 1; i++) {
        if (inPolygon(p1[i], p2)) vet.push_back(p1[i]);
        for (j = 0; j < (int) p2.size() - 1; j++) {
            if (inPolygon(p2[j], p1)) vet.push_back(p2[j]);
            if (!(p1[i] == p2[j]) || !(p1[i + 1] == p2[j + 1])) {
                p = lineIntersectSeg(p1[i], p1[i + 1], p2[j], p2[j + 1]);
                if (inPolygon(p, p1) && inPolygon(p, p2))
                    vet.push_back(p);
            }
        }
    }

    set<Point> s(vet.begin(), vet.end());
    vet.assign(s.begin(), s.end());

    if (vet.size() > 0) vet = CH1(vet);

    return vet;
}

//Calcula a centroid de um poligono
Point centroid(vector<Point> &p) {
    Point c(0, 0);

    for (int i = 0; i < (int) p.size() - 1; i++) {
        c.x += (p[i].x + p[i + 1].x) * ((p[i].x * p[i + 1].y) - (p[i].y * p[i + 1].x ));
        c.y += (p[i].y + p[i + 1].y) * ((p[i].x * p[i + 1].y) - (p[i].y * p[i + 1].x ));
    }

    double a = abs(area(p));
    c.x *= 1.0 / (6 * a);
    c.y *= 1.0 / (6 * a);

    return c;
}

//Diminiu a escala do poligono de modo que a distancia entre o lado do maior (angulo reto)
//e o lado do poligono menor(angulo reto) seja d.
inline vector<Point> reduzirPoligono(vector<Point> &vet, double d) {
    int i;
    Vetor v;
    vector< pair<Point, Point> > lines;

    for (i = 0; i < (int) vet.size() - 1; i++) {
        v = scaleInVector( toVetor( rotate(vet[i + 1] - vet[i], 90) + vet[i], vet[i]),
                d / dist(vet[i], vet[i + 1]));
        lines.push_back( make_pair(translatePoint(vet[i], v), translatePoint(vet[i + 1], v)) );
    }

    for (i = 0; i < (int) vet.size() - 1; i++)
        vet = cutPolygon(lines[i].second, lines[i].first, vet);

    return vet;
}

//Rotaciona um conjunto de pontos por graus graus
void rotatePoligono(vector<Point> ptos, double graus) {
    for (int i = 0; i < int(ptos.size()); ++i)
        ptos[i] = ptos[0] + rotate(ptos[i] - ptos[0], graus);
}

//Calcula o valor do angulo interno de um poligono regular
double angleInternoPoligono(int n) {
    return ((n - 2) * 180.0 / n);
}
//#############################################################################


int main() {
    return 0;
}
