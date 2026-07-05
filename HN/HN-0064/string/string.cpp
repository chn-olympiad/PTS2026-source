#include<bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define mp make_pair
#define fi first
#define se second

using namespace std;

inline void read(int &x){
    x=0;int f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){x=(x<<1)+(x<<3)+(c-'0');c=getchar();}
    x*=f;
}
inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x==0)return ;
    write(x/10);putchar(x%10+'0');
}
inline void print(int x){write(x);putchar('\n');}

const int N = 3010, mod = 998244353, inf = 1e18;

int n, m, c,fl=0;
string s,ans;

int ck(string s, string S, int n){
    int ans = 0;
    for(int i = 0; i < n; i++){
        string t = "";t += s[i];ans += (t < S);
        for(int j = i + 1; j < n; j++) t += s[j], ans += (t < S);
    }
    return ans;
}

void dfs(int x, string t){
    if(x>15)return;
    if(x>n){
        bool tag=0;int tx=x-1;
        for(int i = 0; i < tx; i++){
            if(i + n - 1 >= tx) break;
            string d="";
            for(int j = i; j <= i + n - 1; j++) d = d + t[j];
            if(d == s){tag = 1;break;}
        }
        if(tag){if(ck(t,s,tx)==m){ans=t;fl=1;return;}}
    }
    dfs(x + 1, t + "0");if(fl)return ;
    dfs(x + 1, t + "1");if(fl)return ;
}

int a[N], tot;
int f[N], td[N], w[N];

void solve(){
    read(n);read(m);cin >> s;n=s.size();
    if(c <= 3){
        fl=0;
        string t = "";
        dfs(1, t);
        if(!fl) cout<<"Impossible\n";
        else cout<<ans<<endl;
        return ;
    }
    if(c > 3 && c <= 6){
        string t="0";int d = 1;tot = 0;
        for(int i = 0; i <= m; i++) f[i] = inf,td[i]=0;
        while(ck(t, s, d) <= m) a[++tot] = ck(t, s, d), t=t+'0',d++;
        for(int i=1;i<=tot;i++)if(i>=n)f[a[i]]=i,w[a[i]] = i;
        for(int i = tot; i >= 1; i--){
            for(int j = m; j >= 0; j--){
                if(j - a[i] > 0 && f[j] > f[j - a[i]] + i + 1){
                    f[j] = f[j - a[i]] + i + 1, td[j] = j - a[i], w[j] = i;
                }
            }
        }
        if(f[m]==inf){cout<<"Impossible\n";return ;}
        bool fl = 0;string ans="";cout<<f[m]<<endl;
        while(m!=0){
            int d = w[m];
            for(int i = 1; i <= d; i++) ans+='0';
            if(td[m]!=0)ans+='1';m=td[m];
        }
        cout<<ans<<endl;
        return ;
    }
    if(c > 6 && c <= 9){
        int w = ck(s, s, n);m -= w;
        if(m < 0){cout<<"Impossible\n";return ;}
        cout<<m<<endl;string t=s;int i,res=0,lt=0;
        for(i = n; m > 0; i++, m -= i) res++;
        for(int i = 1; i <= abs(m); i++) res--,lt++;
        for(int i = 1;i<=res;i++)t='0'+t;
        for(int i = 1; i <= lt; i++) t = t + '0';
        cout<<t<<endl;
        return ;
    }
    if(c > 9 && c <= 12){
        int d = m;string t=s;
        while(1){
            if(ck("0"+t,s,t.size()+1)>m)break;t="0"+t;
        }
        while(1){
            if(ck(t+"0",s,t.size()+1)>m)break;t=t+"0";
        }
        cout<<t<<endl;
        return ;
    }
        string t="0";int d = 1;tot = 0;
        for(int i = 0; i <= m; i++) f[i] = inf,td[i]=0;
        while(ck(t, s, d) <= m) a[++tot] = ck(t, s, d), t=t+'0',d++;
        for(int i=1;i<=tot;i++)if(i>=n)f[a[i]]=i,w[a[i]] = i;
        for(int i = tot; i >= 1; i--){
            for(int j = m; j >= 0; j--){
                if(j - a[i] > 0 && f[j] > f[j - a[i]] + i + 1){
                    f[j] = f[j - a[i]] + i + 1, td[j] = j - a[i], w[j] = i;
                }
            }
        }
        if(f[m]==inf){cout<<"Impossible\n";return ;}
        bool fl = 0;string ans="";cout<<f[m]<<endl;
        while(m!=0){
            int d = w[m];
            for(int i = 1; i <= d; i++) ans+='0';
            if(td[m]!=0)ans+='1';m=td[m];
        }
        cout<<ans<<endl;
        return ;
}

signed main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int t;
    read(c);read(t);
    while(t--) solve();
    return 0;
}
//20260307
//