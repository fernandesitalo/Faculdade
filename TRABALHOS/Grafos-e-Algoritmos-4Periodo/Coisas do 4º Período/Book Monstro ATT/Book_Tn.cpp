
#include <iostream>
#include <stdio.h>
#include <math.h>
#include <vector>
#include <algorithm>
#include <string>
#include <sstream>
#include <set>
#include <functional>
#include <limits.h>
#include <bitset> // compact STL for Sieve, better than vector<bool>!

const double EPS = 1e-10;
const double PI = acos(-1.0);

using namespace std;

long long _sieve_size; // ll is defined as: typedef long long ll;
bitset<100000010> bs; // 10^7 should be enough for most cases
vector<int> primes; // compact list of primes in form of vector<int>

// create list of primes in [0..upperbound]
void sieve(long long upperbound) {
    _sieve_size = upperbound + 1; // add 1 to include upperbound
    bs.set(); // set all bits to 1
    bs[0] = bs[1] = 0; // except index 0 and 1

    for (long long i = 2; i <= _sieve_size; i++)
        if (bs[i]) {
            // cross out multiples of i starting from i * i!
            for (long long j = i * i; j <= _sieve_size; j += i) bs[j] = 0;
            primes.push_back((int)i); // add this prime to the list of primes
        }
} // call this method in main method

bool isPrime(long long N) { // a good enough deterministic prime tester
    if (N <= _sieve_size) return bs[N]; // O(1) for small primes
    for (int i = 0; i < (int)primes.size(); i++)
        if (N % primes[i] == 0) return false;
    return true; // it takes longer time if N is a large prime!
} // note: only work for N <= (last prime in vi "primes")^2
// inside int main()

/*Máximo divisor comum - Maior numero inteiro que divide a e b*/
long long gcd(long long a, long long b) { return b == 0 ? a : gcd(b, a % b); }

/*Minimo multiplo comum - Menor valor que é divisivel por a e b*/
long long lcm(long long a, long long b) { return a * (b / gcd(a, b)); }

bool not_is_anagrammatic_prime(int v, int len) {
    int i = 0, aux;
    while (i++ < len){
        aux = v % 10;
        if (aux != 1 && aux != 3 && aux != 7 && aux != 9) return true;
        v = v / 10;
    }
    return false;
}

//Calcula vetor de fatorial.
vector<long long> vet;
void calcVetFat(long long n) {
    vet.push_back(0);
    long long r = 1;
    for (int i = 1; r < n; ++i) {
        r *= i;
        vet.push_back(r);
    }
}

//Verifica se m divide n! - Calcula os fatores primos de um fatorial
bool calcPrimeFactor (int n, int m)
{
    vector<int> primeFactorCount(50000, 0);

    for (size_t i = 0; i < primes.size(); ++i) {
        int tmp = n;
        while ( tmp ) {
            primeFactorCount[ primes[i] ] += tmp / primes[i];
            tmp /= primes[i];
        }
    }

    int ind = 0;

    while ( primes[ind] * primes[ind] <= m ) {
        while ( m % primes[ind] == 0 ) {
            primeFactorCount[ primes[ind] ]--;
            m /= primes[ind];
        }
        ind++;
    }

    if ( m > 1 && n < m) return false;

    for ( size_t i = 0; i < primes.size (); i++ )
        if ( primeFactorCount[ primes[i] ] < 0 ) return false;

    return true;
}

//Calcula o ultimo digito diferente de zero do LCM de 1 a N.
void calcLCM()
{
	sieve(1000000);
    map<int, int> m;
    vector<unsigned long long> vet;
    bool b;

    vet.push_back(0);
    vet.push_back(1);
    vet.push_back(2);
    vet.push_back(6);
    m[2] = 1;
    m[3] = 1;

    unsigned long long v;
    for (int i = 4; i <= 1000000; i++) {
        v = vet[vet.size() - 1];
        map<int, int> factors = primeFactors(i);
        for (auto it : factors) {
            if (b = (m.find(it.first) == m.end()), b || m[it.first] < it.second) {
                if (b) v *= pow(it.first, it.second);
                else v *= pow(it.first, it.second - m[it.first]);
                m[it.first] = it.second;
            }
        }
        while (v % 10 == 0) { v /= 10; }
        v %= 10000000;
        vet.push_back(v);
    }
}

//Maior potencia de m que divide n!
int calcPrimeFactor (int n, int m)
{
    vector<int> primeFactorCount(50000, 0);

    for (size_t i = 0; i < primes.size(); ++i) {
        int tmp = n;
        while ( tmp ) {
            primeFactorCount[ primes[i] ] += tmp / primes[i];
            tmp /= primes[i];
        }
    }

    factors.clear();
    primeFactors(m);

    int count = 0;
    bool falha = false;
    while (true) {
        for (auto i : factors) {
            if (primeFactorCount[i.first] >= i.second)
                primeFactorCount[i.first] -= i.second;
            else falha = true;
        }
        if (falha) break;
        else ++count;
    }

    return count;
}

//Conta a quantidade de digitos que N! tem na base B.
int countDigitNFat(double N, double B) {
    double count = 0;
    for(double i = 2; i <= N; ++i)
        count += log10(i);
    count /= log10(B);
    return floor(count + 1e-9) + 1;
}


vector<long long> primeFactors1(long long N) { // remember: vi is vector<int>, ll is long long
    vector<long long> factors;
    long long PF_idx = 0, PF = primes[PF_idx]; // primes has been populated by sieve
    while (PF * PF <= N) { // stop at sqrt(N); N can get smaller
        if (N % PF == 0) {
            factors.push_back(PF);
            while (N % PF == 0) { N /= PF; } // remove PF
        }
        PF = primes[++PF_idx]; // only consider primes!
    }
    if (N != 1) factors.push_back(N); // special case if N is a prime
    return factors; // if N does not fit in 32-bit integer and is a prime
}

map<int, int> primeFactors2(long long N) { // remember: vi is vector<int>, ll is long long
    map<int, int> factors;
    long long PF_idx = 0, PF = primes[PF_idx]; // primes has been populated by sieve
    while (PF * PF <= N) { // stop at sqrt(N); N can get smaller
        if (N % PF == 0) {
            int count = 0;
            while (N % PF == 0) { N /= PF; count++; } // remove PF
            factors[PF] = count;
        }
        PF = primes[++PF_idx]; // only consider primes!
    }
    if (N != 1) factors[N] = 1; // special case if N is a prime
    return factors; // if N does not fit in 32-bit integer and is a prime
}

map<int, int> factors;

void primeFactors3(long long N) { // remember: vi is vector<int>, ll is long long

    long long PF_idx = 0, PF = primes[PF_idx]; // primes has been populated by sieve
    while (PF * PF <= N && PF < primes.size()) { // stop at sqrt(N); N can get smaller
        if (N % PF == 0) {
            int count = 0;
            //printf("N = %llu PF = %llu\n", N, PF);
            while (N % PF == 0) { N /= PF; count++; } // remove PF
            if (factors.find(PF) != factors.end()) factors[PF] += count;
            else factors[PF] = count;
        }
        PF = primes[++PF_idx]; // only consider primes!
    }
    if (N != 1) {
        if (factors.find(N) != factors.end()) factors[N] += 1;
        else factors[N] = 1;
    }
    //return factors; // if N does not fit in 32-bit integer and is a prime
}


//Conta o numero de fatores primos
long long numPF(long long N) {
    long long PF_idx = 0, PF = primes[PF_idx], ans = 0;
    while (PF * PF <= N) {
        while (N % PF == 0) { N /= PF; ans++; }
        PF = primes[++PF_idx];
    }
    if (N != 1) ans++;
    return ans;
}

//numDiffPF(N);
//sumPF(N);

long long numDiv(long long N) {
    long long PF_idx = 0, PF = primes[PF_idx], ans = 1; // start from ans = 1
    while (PF * PF <= N) {
        long long power = 0; // count the power
        while (N % PF == 0) { N /= PF; power++; }
        ans *= (power + 1); // according to the formula
        PF = primes[++PF_idx];
    }
    if (N != 1) ans *= 2; // (last factor has pow = 1, we add 1 to it)
    return ans;
}

long long sumDiv(long long N) {
    long long PF_idx = 0, PF = primes[PF_idx], ans = 1; // start from ans = 1
    while (PF * PF <= N) {
        long long power = 0;
        while (N % PF == 0) { N /= PF; power++; }
        ans *= ((long long)pow((double)PF, power + 1.0) - 1) / (PF - 1);
        PF = primes[++PF_idx];
    }
    if (N != 1) ans *= ((long long)pow((double)N, 2.0) - 1) / (N - 1); // last
    return ans;
}

long long EulerPhi(long long N) {
    long long PF_idx = 0, PF = primes[PF_idx], ans = N; // start from ans = N
    while (PF * PF <= N) {
        if (N % PF == 0) ans -= ans / PF; // only count unique factor
        while (N % PF == 0) N /= PF;
        PF = primes[++PF_idx];
    }
    if (N != 1) ans -= ans / N; // last factor
    return ans;
}

#define MAX_N 1000000
int mat[3][MAX_N];

void calcVetNumDiffPF() {
    memset(mat[0], 0, sizeof mat[0]);
    for (int i = 2; i < MAX_N; i++)
        if (mat[0][i] == 0) // i is a prime number
            for (int j = i; j < MAX_N; j += i)
                mat[0][j]++; // increase the values of multiples of i
}

/*
 * b = base
 * p = expoente (potencia)
 * m = modulo
 * */
long bigPow(long b, int p, int m) {
    long mask = 1;
    long pow2 = b % m;
    long r = 1;
    while (mask){
        if (p & mask)
            r = (r * pow2) % m;
        pow2 = (pow2*pow2) % m;
        mask <<= 1;
    }
    return r;
}

#define digits(i) (int)((log(i)/log(10))+1)

// store x, y, and d as global variables
long x, y, d;

void extendedEuclid(long a, long b) {
    if (b == 0) { x = 1; y = 0; d = a; return; } // base case
    extendedEuclid(b, a % b); // similar as the original gcd
    long x1 = y;
    long y1 = x - (a / b) * y;
    x = x1;
    y = y1;
}

inline int mod(int x, int n) {
    x = x % n;
    if (x < 0) x += n;
    return x;
}

long n, c1, n1, c2, n2, k, g, custo, kmin, kmax;


bool solutionEq() {
    extendedEuclid(n1, n2);
    g = gcd(n1, n2);

    if (n % g) return false;

    x *= n / g;
    y *= n / g;

    kmin = ceil(-x * g / double(n2));
    kmax = floor(y * g / double(n1));

    if (kmin > kmax) return false;

    custo = c1 * n2  - c2 * n1;
    k = ((custo * kmin < custo * kmax) ? kmin : kmax);

    x += (n2 / g) * k;
    y -= (n1 / g) * k;

    return true;
}

