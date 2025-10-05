#include <iostream>
#include <climits>
#include "RSA.h"
using namespace std;

int main()
{
    unsigned long long p;
    unsigned long long q;
    unsigned long long n;
    unsigned long long lambda;
    unsigned long long d;
    unsigned long long e;
    unsigned long long m;
    unsigned long long c;
    unsigned int seed;
    cout << "Enter a seed: ";
    cin >> seed;
    cout << endl;
    srand(seed);
    p = getPrime(UCHAR_MAX, USHRT_MAX);
    q = getPrime(UCHAR_MAX, USHRT_MAX);
    cout << "p: " << p << endl;
    cout << "q: " << q << endl;
    n = p * q;
    cout << "n: " << n << endl;
    lambda = lcm(p - 1, q - 1);
    cout << "lambda: " << lambda << endl;

    e = getPrime(2, lambda - 1);
    while (lambda % e == 0)
    {
        e = getPrime(2, lambda - 1);
    }
    cout << "e: " << e << endl;
    d = modInverse(e, lambda);
    cout << "d: " << d << endl;
    cout << "Public key: n = " << n << " e = " << e << endl;
    cout << "Private key: n = " << n << " d = " << d << endl;
    cout << "Enter a positive number less than " << n << ":" << endl;
    cin >> m;
    while (m > n)
    {
        cin.ignore(100, ' ');
        cin >> m;
    }
    c = modExp(m, e, n);
    cout << "Cipher: " << c << endl;
    cout << "Decrypted cipher: " << modExp(c, d, n) << endl;


    cout << "----EXTRA CREDIT-----" << endl;
    unsigned long long maybeQ = 0;
    unsigned long long maybeP = 0;
    decryption(n,maybeQ, maybeP);
    cout << "Q: " << maybeQ << "  P: " << maybeP << endl;

    unsigned long long hackLambda = lcm(maybeP - 1, maybeQ - 1);
    cout << "lambda: " << hackLambda << endl;

    unsigned long long hackD = modInverse(e, hackLambda);
    cout << "d: " << hackD << endl;

    unsigned long long hackM = modExp(c, hackD, n);
    cout << hackM << endl;

    return 0;
}