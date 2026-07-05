#include <bits/stdc++.h>
#define rep(i,n) for(int i=0,del##i##verme=int(n);i<del##i##verme;++i)
#define rep1(i,n) for(int i=1,parano##i##a=int(n);i<=parano##i##a;++i)
#define per(i,n) for(int i=int(n)-1;i>=0;--i)
#define per1(i,n) for(int i=int(n);i>=1;--i)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define y0 LingLuo
#define y1 VividCycle
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
const ll mod1=998244353;
const ll mod2=1000000007;
using namespace std;
int ctest,t,n,k;
int dp[2][79][3005][205];
int lst[2][79][3005][205];
int q[96100005],ql,qr;
string s;
int kmp[255],nxt[255][2],c[255],cnt[255];
string answer;
void recover(int nok,int nst,int nres,int nlen)
{
    if(nok==0&&nst==0&&nres==0&&nlen==0) return ;
    int val=lst[nok][nst][nres][nlen];
    int ok=(val>>27)&1,st=(val>>20)&127,res=(val>>8)&4095,len=(val)&255;
    recover(ok,st,res,len);
    answer+="01"[(val>>28)&1];
}
inline int idx(int ok,int st,int res,int len)
{
    return (ok<<27)|(st<<20)|(res<<8)|len;
}
void Q()
{
    cin>>n>>k>>s;answer="";
    rep1(i,qr)
    {
        int j=q[i];
        dp[j>>27][(j>>20)&127][(j>>8)&4095][j&255]=0;
    }
    ql=qr=0;
    s="?"+s+"?";
    cnt[0]=0;
    if(s[1]=='1')
    {
        nxt[0][0]=0;nxt[0][1]=1;
    }
    else
    {
        nxt[0][0]=1;nxt[0][1]=0;
    }
    rep1(i,n)
    {
        if(i==1) kmp[i]=0;
        else
        {
            kmp[i]=kmp[i-1];
            while(kmp[i]&&s[i]!=s[kmp[i]+1]) kmp[i]=kmp[kmp[i]];
            if(s[i]==s[kmp[i]+1]) ++kmp[i];
        }
        cnt[i]=1+cnt[kmp[i]];
        if(s[i+1]=='0') nxt[i][0]=i+1;
        else nxt[i][0]=nxt[kmp[i]][0];
        if(s[i+1]=='1') nxt[i][1]=i+1;
        else nxt[i][1]=nxt[kmp[i]][1];
    }
    rep(i,n+1) c[i]=cnt[i]+1-cnt[nxt[i][0]];
    q[++qr]=idx(0,0,0,0);dp[0][0][0][0]=1;
    while(ql<qr)
    {
        int val=q[++ql];
        int ok=(val>>27)&1,st=(val>>20)&127,res=(val>>8)&4095,len=(val)&255;
        int v=dp[ok][st][res][len]+1;
    //    cout<<"? "<<ok<<" "<<st<<" "<<res<<" "<<len<<" "<<val<<" dist = "<<v-2<<endl;
        if(res==k&&ok)
        {
            recover(ok,st,res,len);
            cout<<answer<<'\n';
            return ;
        }
        int nwlen=nxt[len][0];
        int nwst=st+c[len]-(len==n);
        int nwres=res+nwst+cnt[nwlen]-(nwlen==n);
        int nwok=ok|(nwlen==n);
      //  cout<<"! "<<nwok<<" "<<nwst<<" "<<nwres<<" "<<nwlen<<" "<<idx(nwok,nwst,nwres,nwlen)<<endl;
        if(nwres<=k&&!dp[nwok][nwst][nwres][nwlen])
        {
            dp[nwok][nwst][nwres][nwlen]=v;
            lst[nwok][nwst][nwres][nwlen]=val;
            q[++qr]=idx(nwok,nwst,nwres,nwlen);
        }
        nwlen=nxt[len][1];
        nwst=st;
        nwres=res+nwst+cnt[nwlen]-(nwlen==n);
        nwok=ok|(nwlen==n);
      //  cout<<"! "<<nwok<<" "<<nwst<<" "<<nwres<<" "<<nwlen<<" "<<idx(nwok,nwst,nwres,nwlen)<<endl;
        if(nwres<=k&&!dp[nwok][nwst][nwres][nwlen])
        {
            dp[nwok][nwst][nwres][nwlen]=v;
            lst[nwok][nwst][nwres][nwlen]=val|(1<<28);
            q[++qr]=idx(nwok,nwst,nwres,nwlen);
        }
    }
    cout<<"Impossible\n";
}
int main()
{
    #ifndef DEBUG
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    #endif
    ios_base::sync_with_stdio(false);cin.tie(0);
    cin>>ctest>>t;while(t--)Q();
    return 0;
}
// miandui xiongxiande jinhou bie likai wo