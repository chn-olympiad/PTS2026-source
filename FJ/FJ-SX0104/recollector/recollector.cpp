#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int ksm(int s,int cnt){ // guang su mi
    int ret = 1;
    while(cnt){
        if(cnt & 1) ret = 1ll * ret * s % mod;
        s = 1ll * s * s % mod;
        cnt >>= 1;
    }
    return ret;
}
int inv[5002];

int c, TAT;

int n;
vector<int> vec[5002];

int Ans[5002];
int siz[5002], p[5002][5002];
int f[5002], fpie[5002]; // sump
int g[5002], gpie[5002];
int bei[5002], S[5002];
void solve(int pos,int fa){
    
    for(int i=0;i<vec[pos].size();i++){
        int v = vec[pos][i];
        if(v == fa) continue;
        solve(v, pos);
    }

    siz[pos] = 1;
    f[0] = 1, f[1] = 0;
    g[0] = 0, g[1] = 0;
    for(int i=0;i<vec[pos].size();i++){
        int v = vec[pos][i];
        if(v == fa) continue;

        for(int i=siz[pos]+1;i<=siz[pos]+siz[v];i++) f[i] = 0, g[i] = 0;
        for(int i=0;i<=siz[pos];i++){
            gpie[i] = g[i];
            g[i] = 0;
        }
        for(int i=0;i<=siz[pos];i++){
            for(int j=0;j<=siz[v];j++){
                g[i+j] += (1ll * gpie[i] + 1ll * siz[v] * j % mod * f[i] % mod) * p[v][j] % mod;
                if(g[i+j] > mod) g[i+j] -= mod;
            }
        }

        for(int i=0;i<=siz[pos];i++) {
            fpie[i] = f[i];
            f[i] = 0;
        }
        for(int i=0;i<=siz[pos];i++){
            for(int j=0;j<=siz[v];j++) {
                f[i+j] += 1ll * fpie[i] * p[v][j] % mod;
                if(f[i+j] > mod) f[i+j] -= mod;
            }
        }

        siz[pos] = siz[pos] + siz[v];
    }
    
    //cout << pos << endl;
    //for(int i=0;i<=siz[pos];i++) cout << g[i] << ' ';
    //cout << endl;
    
    if(vec[pos].size() == 1 && vec[pos][0] == fa) {
        p[pos][1] = 1;
    }
    else {
        for(int i=0;i<vec[pos].size();i++){
            int v = vec[pos][i];
            if(v == fa) continue;
            for(int j=0;j<=siz[pos];j++) {
                bei[j] = f[j];
            }
            int ss = siz[v];
            int fp;
            while(p[v][ss] == 0)  ss--;
            fp = ksm(p[v][ss], mod-2);
            for(int j=siz[pos]-ss;j>=0;j--){
                S[j] = 1ll * bei[j+ss] * fp % mod;
                for(int k=j;k<=j+ss-1;k++){
                    bei[k] -= 1ll * S[j] * p[v][k-j] % mod;
                    if(bei[k] < 0) bei[k] += mod;
                }
            }
            /*
            if(pos == 1){
                cout << v << endl;
                for(int j=0;j<=siz[pos]-siz[v];j++) cout << S[j] << ' ';
                cout << endl;
            }
            */
            for(int j=0;j<=siz[pos]-siz[v];j++){
                for(int k=0;k<=siz[v];k++){
                    p[pos][k+1] += 1ll * S[j] * p[v][k] % mod * k % mod * inv[j+k] % mod;
                    if(p[pos][k+1] > mod) p[pos][k+1] -= mod;
                }
            }
        }
    }

    for(int i=1;i<=siz[pos];i++) {
        Ans[pos] += 1ll * g[i] * inv[i] % mod;
        if(Ans[pos] > mod) Ans[pos] -= mod;
    }
}

int main(){

    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    inv[1] = 1;
    for(int i=2;i<=5000;i++) inv[i] = 1ll * (mod-mod/i) * inv[mod%i] % mod;

    scanf("%d%d",&c,&TAT);

    for(int o=1;o<=TAT;o++){
        scanf("%d",&n);
        for(int i=1;i<n;i++){
            int u, v;
            scanf("%d%d",&u,&v);
            vec[u].push_back(v);
            vec[v].push_back(u);
        }

        solve(1, 0);

        int Sum = 0;
        for(int i=1;i<=n;i++) Sum = (1ll * Sum + Ans[i]) % mod;
        printf("%d\n",Sum);
        /*
        for(int i=1;i<=n;i++) {
            for(int j=0;j<=siz[i];j++) cout << p[i][j] << ' ';
            cout << endl;
        }
        */
    }

    return 0;
}

/*

g++ recollector.cpp -o recollector -std=gnu++14 -O2 -static
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/