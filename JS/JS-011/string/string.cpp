#include<bits/stdc++.h>
#define rept(i,a,b) for(int i=(a);i<(b);i++)
#define rep(i,n) rept(i,0,n)
#define vi vector<int>
#define pii pair<int,int>
#define pb push_back
#define sz(a) ((int)a.size())
#define all(a) a.begin(),a.end()
#define F first
#define S second
#define il inline
#define re return
#define db double
#define ld long db
#define de(x) cout<<#x<<"="<<x<<"\n"
#define int long long
using namespace std;
const int MOD=998244353,INF=1000000000000000000;
template<typename T>void Mx(T&x,T y){if(x<y)x=y;}
template<typename T>void Mi(T&x,T y){if(x>y)x=y;}
void FIO(string s=""){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}
int pid;
int n,k;
string s;
const string ERR="Impossible\n";
namespace E1{
    int val[3005];
    pii dp[3005];
    void calc(){
        if(n==1){
            cout<<ERR;
            re;
        }
        rep(i,n){
            val[i]=i*(i+1)/2;
        }
        rept(i,n,k+1){
            val[i]=n*(n-1)/2+(n-1)*(i-n+1);
        }
        rep(i,k+1)dp[i]={INF,INF};
        dp[0]={0,-1};
        rept(i,1,k+1){
            for(int j=0;j+val[i]<=k;j++){
                Mi(dp[j+val[i]],{dp[j].F+i+1,i});
            }
        }
        pii ans={INF,INF};
        rept(i,n,k+1)if(val[i]<=k){
            Mi(ans,{dp[k-val[i]].F+i,i});
        }
        if(ans.F==INF){
            cout<<ERR;
            re;
        }
        string t=string(ans.S,'0');
        int x=k-val[ans.S];
        while(x){
            int y=dp[x].S;
            t+='1'+string(y,'0');
            x-=val[y];
        }
        cout<<t<<"\n";
        re;
    }
}
namespace E2{
    int dp[100][3005];
    string chk(int t){
        if(t<n||t*(t+1)/2<k)re "~";
        if(n*(n-1)/2+(n-1)*(t-n+1)>k)re "~";
        int m=t*(t+1)/2-k;
        rep(i,t+1)rep(j,m+1)dp[i][j]=-1;
        rept(i,n-1,t)dp[i][t-i]=0;
        rep(i,t-1)rep(j,m+1){
            if(dp[i][j]>=0){
                dp[i+1][j+(t-i-1)]=i;
                rept(l,i+n+1,t)dp[l][j+(t-l)]=i;
            }
        }
        int x=-1;
        rep(i,t)if(dp[i][m]>=0)x=i;
        if(x<0)re "~";
        string ss=string(t,'0');
        rept(i,x-n+1,x+1)ss[i]='1';
        int y=m;
        while(1){
            int nx=dp[x][y];
            y-=t-x;
            x=nx;
            if(!y)break;
            rept(i,nx-n+1,nx+1)ss[i]='1';
        }
        re ss;
    }
    void calc(){
        rep(i,100){
            string t=chk(i);
            if(t!="~"){
                cout<<t<<"\n";
                re;
            }
        }
        cout<<ERR;
    }
}
void run(){
    cin>>n>>k>>s;
    if(1<=pid&&pid<=3){
        rept(l,1,16){
            rep(msk,1<<l){
                string t="";
                rep(i,l)t+='0'+((msk>>i)&1);
                bool fl=0;
                int cnt=0;
                rep(i,l)rept(j,i,l){
                    string tt=t.substr(i,j-i+1);
                    if(tt<s)cnt++;
                    if(tt==s)fl=1;
                }
                if(fl&&cnt==k){
                    cout<<t<<"\n";
                    re;
                }
            }
        }
        cout<<ERR;
        re;
    }
    if(4<=pid&&pid<=6){
        E1::calc();
    }
    if(7<=pid&&pid<=9){
        E2::calc();
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    FIO("string");
    int T=1;
    cin>>pid>>T;
    while(T--)run();
    re 0;
}