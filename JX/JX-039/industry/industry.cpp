#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int n, m, u[N], v[N], ans, sum, x, tong[N];
void solve1(){
    while(m--){
        int s, t, op1, op2, r;
        cin >> s >> t >> op1 >> op2 >> r;
        if(op1 == 1){
            if(op2 == 1){//1. 1
                if(r == 1){
                    if((s == x && t != x) || (t == x && s != x)) cout << 2 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 3 << endl;
                }
                else if(r ==2){
                    if((s == x && t != x) || (t == x && s != x)) cout << 4 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 7 << endl;
                }
                else{
                    if((s == x && t != x) || (t == x && s != x)) cout << 4 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 9 << endl;
                }
            }
            else{//(1, 0)
                if(r == 1){
                    if((s == x && t != x) || (t == x && s != x)) cout << 1 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 1 << endl;
                }
                else if(r ==2){
                    if((s == x && t != x) || (t == x && s != x)) cout << 2 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 2 << endl;
                }
                else{
                    if((s == x && t != x) || (t == x && s != x)) cout << 2 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 3 << endl;
                }
            }
        }
        else{
            if(op2 == 1){//(0, 1);
                if(r == 1){
                    if((s == x && t != x) || (t == x && s != x)) cout << 1 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 1 << endl;
                }
                else if(r ==2){
                    if((s == x && t != x) || (t == x && s != x)) cout << 2 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 2 << endl;
                }
                else{
                    if((s == x && t != x) || (t == x && s != x)) cout << 2 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 3 << endl;
                }
            }
            else{//(0. 0)
                if(r == 1){
                    if((s == x && t != x) || (t == x && s != x)) cout << 0 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 0 << endl;
                }
                else if(r ==2){
                    if((s == x && t != x) || (t == x && s != x)) cout << 1 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 0 << endl;
                }
                else{
                    if((s == x && t != x) || (t == x && s != x)) cout << 1 << endl;
                    else if(s == x && t == x) cout << 1 << endl;
                    else cout << 1 << endl;
                }
            }
        }
    }
}//SUB1

int main(){
    freopen("industry.in", "r", stdin);
   freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int c;
    cin >> c;
    cin >> n;
    for(int i = 1; i <= n - 1; i++){
        int u, v;
        cin >> u >> v;
        tong[u]++;
        tong[v]++;
        if(i == n - 1){
            if(tong[u] == n - 1) x = u;
            else if(tong[v] == n - 1) x = v;
            else x = 0;
        }
    }
    cin >> m;
    if(x != 0){
       solve1();
    }

    return 0;
}
