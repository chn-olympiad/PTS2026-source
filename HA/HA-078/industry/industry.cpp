#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
inline ll read(){
    ll x=0;int f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
    while(isdigit(ch)){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}
    return x*f;
}
const int N=2e3+5;
// struct Bitset{
//     vector<ull> b;int len;
//     void Resize (int n) {len=n;b.resize((n + 63) >> 6);}
//     void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
//     void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
//     int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
//     bool operator<(const Bitset &B){
//         for(int i=0;i<min((int)b.size(),(int)B.b.size());i++){
//             if(b[i]<B.b[i]) return 1;
//             if(b[i]>B.b[i]) return 0;
//         }
//         if(len>B.len) return 0;
//         return 1;
//     }
//     bool operator==(const Bitset &B){
//         if(len!=B.len) return 0;
//         for(int i=0;i<min((int)b.size(),(int)B.b.size());i++){
//             if(b[i]!=B.b[i]) return 0;
//         }
//         return 1;
//     }
//     void operator+=(const Bitset &B) {
//         if
//         for (size_t i = 0; i < b.size(); i++)
//             b[i] ^= B.b[i];
//     }
// };
int n,m,f[N][N];
vector<int> v[N];
string s[N],ss[N],now;
pair<string,int> res[N];
void dfs(int x,int fa){
    for(auto u:v[x]){
        if(u==fa) continue;
        dfs(u,x);
    }
    int cnt=0;
    for(auto u:v[x]){
        if(u==fa) continue;
        ss[++cnt]=s[u];
    }
    sort(ss+1,ss+cnt+1);
    s[x]="1";
    for(int i=1;i<=cnt;i++) s[x]+=ss[i];
    s[x]+="0";
    return;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    n=read();n=read();
    int a,b;
    for(int i=2;i<=n;i++){
        a=read();b=read();
        v[a].push_back(b);
        v[b].push_back(a);
    }
    for(int i=1;i<=n;i++){
        dfs(i,0);
        for(int j=1;j<=n;j++) res[j]=make_pair(s[j],j);
        sort(res+1,res+n+1);
        reverse(res+1,res+n+1);
        f[i][res[1].second]=1;
        for(int j=2;j<=n;j++){
            if(res[j].first==res[j-1].first) f[i][res[j].second]=f[i][res[j].second];
            else f[i][res[j].second]=j;
        }
    }
    m=read();
    int S,T,op1,op2,R;
    while(m--){
        S=read();T=read();op1=read();op2=read();R=read();
        printf("%d\n",(int)(f[S][T]<=R));
    }
    return 0;
}