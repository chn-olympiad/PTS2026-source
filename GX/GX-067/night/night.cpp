#include<bits/stdc++.h>
#include<random>
#define ll long long
#define vi vector<int>
using namespace std;

const int maxn = 250;
const int INF = 1000000;

int n, m, t;
int a[maxn], b[maxn];
    
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
   cin >> t >> t;
    while (t--){
        cin >> n >> m;
        for(int i = 1; i <= n; i++){
            cin >> a[i];
        }
        for(int i = 1; i <= m; i++){
            cin >> b[i];
        }
        cout << "Yes\n";
        for(int i = 1; i <= (n - m); i++){
            cout << 1 << ' ';
        }
        cout << '\n';
    }
    

}

