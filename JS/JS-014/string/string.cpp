#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define fir first
#define sec second
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f3f3f3f3f;
const int mod=998244353;
int n,m;
int tid;
string s,ans;
bool dp[210][55][2010][2];
int f1[210][55][2010][2],f2[210][55][2010][2];
bool f3[210][55][2010][2];
bool op[210][55][2010][2];
int f[2010][2010],lst[2010][2010],lp[2010][2010];
void solve()
{
    cin>>n>>m>>s;
    if(tid<=3)
    {
        for(int i=n;i<=15;i++)
        {
            for(int j=0;j<(1<<i);j++)
            {
                string t;
                for(int k=0;k<i;k++)t+=(char)(((j>>k)&1)+'0');
                bool flag=0;
                for(int k=0;k<=i-n;k++)
                {
                    bool pf=1;
                    for(int l=0;l<n;l++)if(s[l]!=t[k+l]){pf=0;break;}
                    if(pf){flag=1;break;}
                }
                if(!flag)continue;
                int c=0;
                for(int k=0;k<i;k++)
                {
                    string tmp="";
                    for(int l=k;l<i;l++)
                    {
                        tmp+=t[l];
                        if(tmp<s)c++;
                    }
                }
                if(c==m)
                {
                    cout<<t<<'\n';
                    return;
                }
            }
        }
        cout<<"Impossible\n";
        return;
    }
    else if(tid<=6)
    {
        if(n==1||n-1+n*(n-1)/2>m)
        {
            cout<<"Impossible\n";
            return;
        }
        memset(f,0x3f,sizeof(f));
        for(int i=n;i<=m;i++)
        {
            int x=(n-1)*(i-n+1)+(n-1)*n/2;
            if(x<=m)f[0][x]=i,lst[0][x]=i,lp[0][x]=0;
        }
        int px,py,pmn=inf;
        for(int i=0;i<=m;i++)for(int j=0;j<=m;j++)if(f[i][j]<pmn)
        {
//            cout<<"(("<<i<<" "<<j<<" "<<f[i][j]<<"))"<<endl;
            if(j==m){px=i,py=j,pmn=f[i][j];continue;}
            for(int l=1;l<n-1;l++)
            {
                int k=j+l*(l+1)/2;
                if(k<=m)
                {
                    int pf=f[i][j]+l+1;
                    if(pf<f[i+1][k])f[i+1][k]=pf,lst[i+1][k]=l,lp[i+1][k]=j;
                }
            }
        }
        ans="";
        while(px)
        {
            int pl=lst[px][py];
            for(int i=1;i<=pl;i++)ans+='0';
            ans+='1';
            py=lp[px][py];
            px--;
        }
        for(int i=1;i<=lst[0][py];i++)ans+='0';

//        int pcnt=0;
//        for(int i=0;i<ans.size();i++)
//        {
//            string tmp="";
//            for(int j=i;j<ans.size();j++)
//            {
//                tmp+=ans[j];
//                if(tmp>=s)break;
////                cout<<"..."<<tmp<<endl;
//                pcnt++;
//            }
//        }
//        cout<<"((("<<pcnt<<'\n';

        cout<<ans<<'\n';
        return;
    }
    else if(tid<=9)
    {
        memset(dp,0,sizeof(dp));
        dp[0][0][0][0]=1;
        int pi,pj,pk,pp;
        bool flag=0;
        for(int i=0;i<120;i++)
        {
            for(int j=0;j<=n;j++)for(int k=0;k<=m;k++)for(int p=0;p<2;p++)if(dp[i][j][k][p])
            {
                if(k==m&&p)
                {
                    pi=i,pj=j,pk=k,pp=p,flag=1;
//                    cout<<"!!!"<<pi<<" "<<pj<<" "<<pk<<" "<<pp<<"   "<<f1[pi][pj][pk][pp]<<"   "<<f2[pi][pj][pk][pp]<<"   "<<f3[pi][pj][pk][pp]<<'\n';
                    goto nxt;
                }
                // 0
                if(k+(i+1)<=m)
                {
                    dp[i+1][0][k+i+1][p]=1;
                    f1[i+1][0][k+i+1][p]=j;
                    f2[i+1][0][k+i+1][p]=k;
                    f3[i+1][0][k+i+1][p]=p;
                    op[i+1][0][k+i+1][p]=0;
                }
                // 1
                if(k+(j+1>=n?n-1:i+1)<=m)
                {
                    int nj=min(j+1,n),nk=k+(j+1>=n?n-1:i+1),np=p|(nj==n);
                    dp[i+1][nj][nk][np]=1;
                    f1[i+1][nj][nk][np]=j;
                    f2[i+1][nj][nk][np]=k;
                    f3[i+1][nj][nk][np]=p;
                    op[i+1][nj][nk][np]=1;
                }
            }
        }
nxt:
        if(!flag){cout<<"Impossible\n";return;}
        ans="";
        while(pi)
        {
            ans+=(char)('0'+op[pi][pj][pk][pp]);
//            cout<<"???"<<pi<<" "<<pj<<" "<<pk<<" "<<pp<<endl;
            int npj=f1[pi][pj][pk][pp];
            int npk=f2[pi][pj][pk][pp];
            int npp=f3[pi][pj][pk][pp];
            pi--,pj=npj,pk=npk,pp=npp;
        }
//        int pcnt=0;
//        for(int i=0;i<ans.size();i++)
//        {
//            string tmp="";
//            for(int j=i;j<ans.size();j++)
//            {
//                tmp+=ans[j];
//                if(tmp>=s)break;
////                cout<<"..."<<tmp<<endl;
//                pcnt++;
//            }
//        }
//        cout<<"((("<<pcnt<<'\n';
        cout<<ans<<'\n';
        return;
    }
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t;
    cin>>tid>>t;
    while(t--)solve();
    return 0;
}
