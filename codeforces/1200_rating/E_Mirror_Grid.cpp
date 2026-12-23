#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define endl "\n"

const int MOD = 1e9 + 7;

vector<int> sieve(int n){
    vector<int> is_prime(n + 1, 1);
    is_prime[0] = is_prime[1] = 0;
    
    for(int i = 2; i * i <= n; i++){
        if(is_prime[i]){
            for(int j = i * i; j <= n; j += i){
                is_prime[j] = 0;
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
    ios::sync_with_stdio(0);
    cin.tie(NULL);
    cout.tie(NULL);
    
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vector<vector<int>> a(n, vector<int>(n));
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                char c;
                cin >> c;
                a[i][j] = c-'0'; }}
        int count_0 = 0, count_1 = 0, ans = 0;
        if(n%2 == 0){
            for(int i = 0; i < n/2; i++){
                for(int j = 0; j < n/2; j++){
                    count_0 = 0, count_1 = 0;
                    if(a[i][j] == 1){
                        count_1++; }
                    else{
                        count_0++; }
                    if(a[j][n-1-i] == 1){
                        count_1++; }
                    else{
                        count_0++; }
                    if(a[n-1-i][n-1-j] == 1){
                        count_1++; }
                    else{
                        count_0++; }
                    if(a[n-1-j][i] == 1){
                        count_1++; }
                    else{
                        count_0++; }
                    if(count_1 > count_0){
                        ans += count_0; }
                    else{
                        ans += count_1; }}}}
        else{
            for(int i = 0; i < n/2; i++){
                for(int j = 0; j < (n/2) + 1; j++){
                    count_0 = 0, count_1 = 0;
                    if(a[i][j] == 1){
                        count_1++; }
                    else{
                        count_0++; }
                    if(a[j][n-1-i] == 1){
                        count_1++; }
                    else{
                        count_0++; }
                    if(a[n-1-i][n-1-j] == 1){
                        count_1++; }
                    else{
                        count_0++; }
                    if(a[n-1-j][i] == 1){
                        count_1++; }
                    else{
                        count_0++; }
                    if(count_1 > count_0){
                        ans += count_0; }
                    else{
                        ans += count_1; }}}}
        cout << ans << endl;
    }
    return 0;
}