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

long long power(long long a, long long b){
    if(b == 0){
        return 1;
    }

    long long half_power = power(a, b/2);
    if(b % 2 == 0){
        return (half_power * half_power) % MOD;
    }
    else{
        return (((half_power * half_power) % MOD) * (a % MOD)) % MOD;
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    int t;
    cin >> t;
    while(t--){
        int n, s;
        cin >> n >> s;
        vector<ll> a(n);
        for(int i = 0; i < n; i++){
            cin >> a[i]; }
        int count_1 = 0;
        for(int i = 0; i < n; i++){
            if(a[i] == 1){
                count_1++; }}
        vector<ll> idx;
        if(count_1 < s){
            cout << -1 << endl; }
        else{
            for(int i = 0; i < n; i++){
                if(a[i] == 1){
                    idx.push_back(i+1); }}
            int rem = count_1-s;
            ll ans = n;
            for(int l = 0; l <= rem; l++){
                int r = rem-l;
                ll left_cost = 0;
                ll right_cost = 0;
                if(l > 0){
                    left_cost = idx[l-1]; }
                if(r > 0){
                    right_cost = (n+1) - idx[count_1-r]; }
                if(left_cost+right_cost < ans){
                    ans = left_cost+right_cost; }}
            cout << ans << endl; }
    }
    return 0;
}