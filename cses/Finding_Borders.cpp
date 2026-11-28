#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define endl "\n"

const int MOD = 1e9 + 7;

vector<int> sieve(int n){
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    
    for(int i = 2; i * i <= n; i++){
        if(is_prime[i]){
            for(int j = i * i; j <= n; j += i){
                is_prime[j] = false;
            }
        }
    }
    
    vector<int> primes;
    for(int i = 2; i <= n; i++){
        if(is_prime[i]){
            primes.push_back(i);
        }
    }
    
    return primes;
}

vector<int> prime_factorization(long long n){
    vector<int> facts;
    for(long long i = 2; i*i <= n; i++){
        while(n % i == 0){
            facts.push_back(i);
            n /= i;
        }
    }
    if(n > 1){
        facts.push_back(n);
    }
    
    return facts;
}

long long power(long long a, long long b, long long MOD1){
    if(b == 0){
        return 1;
    }

    long long half_power = power(a, b/2, MOD1);
    if(b % 2 == 0){
        return (half_power * half_power) % MOD1;
    }
    else{
        return (((half_power * half_power) % MOD1) * (a % MOD1)) % MOD1;
    }
}

ll modulo_inverse(ll base, ll mod){
    return power(base, mod-2, mod);
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    int t=1;
    while(t--){
        string s;
        cin >> s;
        int n = s.size();
        ll p1 = 31, mod1 = 1e9+7;
        ll p2 = 37, mod2 = 1e9+9;
        vector<ll> pow1(n, 1), pow2(n, 1);
        for(ll i = 1; i < n; i++){
            pow1[i] = (pow1[i-1]*p1)%mod1;
            pow2[i] = (pow2[i-1]*p2)%mod2; }
        vector<ll> hsh1(n, 0);
        vector<ll> hsh2(n, 0);
        hsh1[0] = hsh2[0] = s[0]-'a'+1;
        for(ll i = 1; i < n; i++){
            hsh1[i] = (hsh1[i-1]+(s[i]-'a'+1)*pow1[i])%mod1;
            hsh2[i] = (hsh2[i-1]+(s[i]-'a'+1)*pow2[i])%mod2; }
        for(ll len = 1; len < n; len++){
            ll hsh1prefix = (hsh1[len-1]*pow1[n-len])%mod1;
            ll hsh2prefix = (hsh2[len-1]*pow2[n-len])%mod2;
            ll hsh1suffix = ((hsh1[n-1]-hsh1[n-1-len])+mod1)%mod1;
            ll hsh2suffix = ((hsh2[n-1]-hsh2[n-1-len])+mod2)%mod2;
            if(hsh1prefix == hsh1suffix && hsh2prefix == hsh2suffix){
                cout << len << " "; }}
        cout << endl;
    }
    return 0;
}