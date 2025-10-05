#include "RSA.h"
#include <iostream>
#include <climits>
using namespace std;

bool isPrime(unsigned long long n)
{
    if (n <= 1) { return false; }
    for (unsigned long long i = 2; i < n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}
unsigned long long getPrime(unsigned long long min, unsigned long long max)
{
    unsigned long long primeNum;
    do {
        primeNum = rand() % (max - min + 1) + min;
    } while (!isPrime(primeNum));
    return primeNum;
}
unsigned long long gcd(unsigned long long x, unsigned long long y)
{
    if (x == 0) { return y; }
    return gcd(y % x, x);
}
unsigned long long lcm(unsigned long long x, unsigned long long y)
{
    return (x * y) / gcd(x, y);
}
unsigned long long modInverse(unsigned long long e, unsigned long long lam)
{
    unsigned long long d = 0;
    unsigned long long one = 0;
    do {
        one = (d * e) % lam;
        if (one == 1) { break; }
        d++;
    } while (one != 1);
    return d;
}
unsigned long long modExp(unsigned long long base, unsigned long long exp, unsigned long long n)
{
    unsigned long long ans = 1;
    for (unsigned long long i = 0; i < exp; i++)
    {
        ans = (ans * base) % n;
    }
    return ans;
}
void decryption(unsigned long long n, unsigned long long& maybeQ, unsigned long long& maybeP)
{
    for (unsigned long long i = UCHAR_MAX; i <= USHRT_MAX; i++)
    {
        if (n % i == 0)
        {
            unsigned long long temp = n / i;
            if (isPrime(i) && isPrime(temp))
            {
                maybeQ = temp;
                maybeP = i;
            }
        }
    }
}