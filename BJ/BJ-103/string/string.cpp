#include<bits/stdc++.h>
// #define int long long
#define hh(i,a,b) for(int i=(a);i<=(b);++i)
#define reb(i,n) hh(i,0,(n)-1)
#define re0(i,n) hh(i,0,n)
#define lob(i,n) for(int i=n;i>=0;--i)
#define pb push_back
#define rep(i,n) for(int i=1;i<=n;++i)
#define FILE(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
#define pii pair<int,int>
#define X first
#define Y second
#define mem(a,b) memset(a,b,sizeof a)
#define lop(i,n) for(int i=n;i;--i)
using namespace std;
const int N=5005,MXT=415,mod=998244353;
double Time(){
    return 1.*clock()/CLOCKS_PER_SEC;
}
void Add(int&a,int b){
    a+=b;if(a>=mod)a-=mod;
}
bool __st;
// bool f[2005][51],g[2005][51];
bool dp[MXT+1][2005][51][2],chs[MXT+1][2005][51][2];
int n,k;
string s;
bool op1,op0,opbf;
struct fr{
    int sum,eqa;bool op;
}gg[MXT+1][2005][51][2];
bool small(string x,string y){
    reb(i,min(x.size(),y.size())){
        if(x[i]!=y[i])return x[i]<y[i];
    }
    return x.size()<y.size();
}
void bfc(){
    hh(len,n,15){
        // cout<<"Len : "<<len<<"\n";
        reb(i,1<<len){
            int zl=0;bool op=0;
            // cout<<"% "<<i<<"\n";
            reb(l,len){
                string ss="";
                if(zl>k)break;
                hh(r,l,len-1){
                    int bit=((i>>r)&1);
                    ss.pb((char)(bit+'0'));
                    // cout<<"! "<<l<<"~"<<r<<' '<<ss<<"\n";
                    if(r-l+1==n){
                        if(ss==s){op=1;break;}
                        if(small(ss,s)){zl+=len-r;}
                        break;
                    }
                    if(small(ss,s)){zl++;}
                    else if(small(s,ss))break;
                }
            }
            if(zl==k&&op){
                while(len--)cout<<(i&1),i>>=1;cout<<"\n";
                return;
            }
        }
    }
    cout<<"Impossible\n";
}
namespace bf0{
    int f[2005];
    pii dp[2005];
    void opt(int now){
        int yy=dp[now].Y;
        rep(i,yy)cout<<"0";
        if(f[yy]!=now){
            cout<<"1";opt(now-f[yy]);
        }
    }
    void wk0(){
        int now=n*(n+1)/2-1;
        if(now>k)return cout<<"Impossible\n",void();
        if(n==1)return cout<<"Impossible\n",void();
        if(n==2){
            while(k--)cout<<0;cout<<"\n";return;
        }
        int tot=0;
        rep(i,2000){
            if(i<n){f[i]=i*(i+1)/2;continue;}
            f[i]=f[i-1]+n-1;
            // if(f[i]>=k){
            //     cerr<<"! "<<f[i]<<'\n';
            //     while(1);
            // }
            if(f[i]<=k)tot=i;
            else break;
        }
        mem(dp,0x3f);
        hh(i,n,tot)dp[f[i]]={i,i};
        lop(i,tot)
        hh(sum,f[i],k){
            int nw=dp[sum-f[i]].X+i+1;
            if(nw<dp[sum].X)dp[sum]={nw,i};
        }
        if(dp[k].X<=2000){
            opt(k);cout<<"\n";
            return;
        }
        cout<<"Impossible\n";
    }
}
bool __ed;
void ggs(int len,int sum,int eqa,bool op){
    if(len==0)return;
    cout<<chs[len][sum][eqa][op];
    ggs(len-1,gg[len][sum][eqa][op].sum,
    gg[len][sum][eqa][op].eqa,
    gg[len][sum][eqa][op].op);
}
void wk1(){
    int now=n*(n+1)/2-1;
    if(now>k)return cout<<"Impossible\n",void();
    mem(dp,0);
    dp[0][0][0][0]=1;
    reb(len,MXT){
        int mx=len*(len+1)/2;
        mx=min(mx,k);
        re0(eqa,min(n,len))
        if(dp[len][k][eqa][1]){
            return ggs(len,k,eqa,1),cout<<"\n",void();
        }
        re0(sum,mx)
        re0(eqa,min(n,len)){
            reb(op,2){
                if(!dp[len][sum][eqa][op])continue;
                // chs0
                if(sum+len+1<=k){
                    dp[len+1][sum+len+1][0][op]=1;
                    chs[len+1][sum+len+1][0][op]=0;
                    gg[len+1][sum+len+1][0][op]={sum,eqa,op};
                }
                // chs1
                int neqa=min(n,eqa+1),nlen=sum;
                if(neqa==n)nlen+=n-1;
                else nlen+=len+1;
                if(nlen<=k){
                    bool nop=op|(neqa==n);
                    dp[len+1][nlen][neqa][nop]=1;
                    chs[len+1][nlen][neqa][nop]=1;
                    gg[len+1][nlen][neqa][nop]={sum,eqa,op};
                }
            }
        }
    }
    cout<<"Impossible\n";
}
int solve(){
    cin>>n>>k>>s;
    if(opbf)bfc();
    else if(op0)bf0::wk0();
    else wk1();
    return 0;
}
main(){
    // cout<<(&__st-&__ed)/1024./1024<<"MB\n";
    FILE("string");
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int c,T=1;
    cin>>c>>T;
    if(c<=3)opbf=1;
    else if(c<=6)op0=1;
    else op1=1;
    while(T--)solve();
    // cerr << Time() << "\n";
    return 0;
}