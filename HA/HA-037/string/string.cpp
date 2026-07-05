#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define siz(s) ((int)s.size())
#define P pair<int,int>
#define fi first
#define se second
#define a(x) array<int,x>
inline void cn(int &x,int y){
    x=min(x,y);
}
inline void cm(int &x,int y){
    x=max(x,y);
}
bool stm;
void ot(vector<int> a,string s=""){
    cerr<<s<<":";
    for(auto nw:a)cerr<<nw<<' ';
    cerr<<'\n';
}
const int N=3e3+10,M=300,inf=1e18;
int tst,n,m,lm;
string s;
void qt(){
    cout<<"Impossible\n";
}
namespace sub4{ //!!!2e3    
    const int M=133,N=2e3+9;
    bitset<N> f[M][M][M][2];
    int a,b;
    inline int vl(int i,int x,int y){
        if(x<a)return x;
        else if(x>a)return i;
        else{
            if(y<b)return i;
            else return n-1;
        }
    }
    void gs(int i,int j,int k,int t,int m){
        if(!i)return;
        // assert(f[i][j][k][t][m]);
        for(int tj=0;tj<=i;tj++){
            for(int tk=0;tk+tj<=i;tk++){
                for(auto tt:{0,1}){
                    int nw=vl(i,j,k);
                    if(tj+1==j&&tk==k&&t==(tt|(j==a&&k>=b))){
                        if(m-nw>=0&&f[i-1][tj][tk][tt][m-nw]){
                            cout<<0;gs(i-1,tj,tk,tt,m-nw);return;
                        }
                    }
                    if(!j&&(1+(!tj)*tk)==k&&t==tt){
                        if(m-nw>=0&&f[i-1][tj][tk][tt][m-nw]){
                            cout<<1;gs(i-1,tj,tk,tt,m-nw);return;
                        }
                    }
                }
            }   
        }
        // assert(0);
    }
    void solve(){   
        a=b=0;
        for(int i=0;i<siz(s);i++)if(s[i]=='0')a++;
        b=n-a;
        // cerr<<a<<' '<<b<<'\n';
        for(int i=0;i<M;i++)for(int j=0;j<M;j++)for(int k=0;k<M;k++)f[i][j][k][0].reset(),f[i][j][k][1].reset();
        f[0][0][0][0][0]=1;
        for(int i=0;i<lm;i++){
            for(int j=0;j<=i;j++){
                for(int k=0;k+j<=i;k++){
                    for(auto t:{0,1}){
                        bitset<N> &fn=f[i][j][k][t];
                        if(!fn.any())continue;
                        f[i+1][j+1][k][t|(j+1==a&&k>=b)]|=(fn<<vl(i+1,j+1,k));
                        f[i+1][0][1+(!j)*k][t]|=(fn<<vl(i+1,0,1+(!j)*k));
                    }
                }
            }
            for(int j=0;j<=i+1;j++){
                for(int k=0;k+j<=i+1;k++){
                    if(f[i+1][j][k][1][m]){
                        gs(i+1,j,k,1,m);
                        cout<<'\n';
                        return;
                    }
                }
            }
        }
        qt();
    }
}
namespace sub1{
    int ck(string mu){
        int fl=0;
        for(int i=0;i<siz(mu);i++){
            if(mu.substr(i,n)==s)fl=1;
        }
        if(!fl)return 0;
        int ans=0;
        for(int i=0;i<siz(mu);i++){
            for(int j=i;j<siz(mu);j++){
                string nw=mu.substr(i,j-i+1);
                if(nw<s)ans++;
            }
        }
        return ans==m;
    }
    void solve(){
        for(int i=1;i<=15;i++){
            int S=1<<i;
            for(int s=0;s<S;s++){
                string mu="";
                for(int j=0;j<i;j++)mu+=to_string(s>>j&1);
                if(ck(mu)){
                    cout<<mu<<'\n';return;
                }
            }
        }
        qt();
    }
}
namespace sub3{ //!!!2e3
    bitset<N> f[M][M][2];
    void gs(int i,int j,int t,int m){
        if(!i)return;
        // assert(f[i][j][t][m]);
        if(!j&&m-i>=0){
            for(int tj=0;tj<=i;tj++){
                if(f[i-1][tj][t][m-i]){
                    cout<<0;gs(i-1,tj,t,m-i);return;
                }
            }
        }
        int tg=(j>=n?n-1:i);
        if(j&&m-tg>=0){
            if((t==0||(j>=n))&&f[i-1][j-1][0][m-tg]){
                cout<<1;gs(i-1,j-1,0,m-tg);return;
            }else if((t==1)&&f[i-1][j-1][1][m-tg]){
                cout<<1;gs(i-1,j-1,1,m-tg);return;
            }
        }
        // assert(0);
    }
    void solve(){   
        for(int i=0;i<M;i++)for(int j=0;j<M;j++)f[i][j][0].reset(),f[i][j][1].reset();
        f[0][0][0][0]=1;
        for(int i=0;i<M-10;i++){
            for(int j=0;j<=i;j++){
                for(auto t:{0,1}){
                    bitset<N> &fn=f[i][j][t];
                    f[i+1][0][t]|=(fn<<i+1);
                    int tg=(j+1>=n?n-1:i+1);
                    f[i+1][j+1][t|(j+1>=n)]|=(fn<<tg);
                }
            }
            for(int j=0;j<=i+1;j++){
                if(f[i+1][j][1][m]){
                    gs(i+1,j,1,m);
                    cout<<'\n';
                    return;
                }
            }
        }
        qt();
    }
}
namespace sub2{
    int g[N];
    void solve(){
        if(s=="0"){
            qt();return;
        }
        int sum=0,len=0;
        while(sum<=m){
            len++;
            sum+=min(n-1,len);
            g[len]=sum;
        }
        while(g[len]>m)len--;
        vector<int> f(m+10,inf),h(m+10,0);
        for(int i=n;i<=len;i++)f[g[i]]=i,h[g[i]]=i;
        for(int i=1;i<=m;i++){
            for(int j=1;j<=len&&g[j]<=i;j++){
                if(f[i-g[j]]+j+1<f[i]){
                    f[i]=f[i-g[j]]+j+1;
                    h[i]=j;
                }
            }   
        }
        if(f[m]>=inf){
            qt();
        }else{
            string s="";
            int x=m;
            while(x){
                if(siz(s))s+='1';
                for(int j=1;j<=h[x];j++)s+='0';
                x-=g[h[x]];
            }
            cout<<s<<'\n';
        }
    }
}
void solve(){
    cin>>n>>m>>s;
    int f0=1,f1=1;
    for(int i=0;i<siz(s);i++){
        if(s[i]=='1')f0=0;
        else f1=0;
    }
    // sub3::solve();
    lm=n+80;
    if(tst<=3)sub1::solve();
    else if(f0)sub2::solve();
    else if(f1)sub3::solve();
    else sub4::solve();
    // if(f0){
    //     sub1::solve();
    // }else if(f1){
    //     sub2::solve();
    // }else{
    //     sub4::solve();
    // }else 
}
bool edm;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cerr<<&edm-&stm<<'\n';
    if(abs(&edm-&stm)>200000000)cerr<<"MLE!!!\n";
    int stc=clock();
    int T;
    cin>>tst>>T;
    while(T--)solve();
    cerr<<'\n'<<(clock()-stc)*1e3/CLOCKS_PER_SEC;
    return 0;
}
/*
1.5k 10min

0!!!
*/