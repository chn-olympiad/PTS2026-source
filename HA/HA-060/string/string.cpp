#include<bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(),(x).end()
typedef long long ll;
#define infi 0x3f3f3f3f
#define infl 0x3f3f3f3f3f3f3f3f
typedef unsigned int uint;
typedef unsigned long long ull;
template<typename T,typename N>
void dmin(T&x,const N&y)
{
    if(x>y)
        x=y;
}
template<typename T,typename N>
void dmax(T&x,const N&y)
{
    if(x<y)
        x=y;
}
void solve()
{
    int n,m;
    cin>>n>>m;
    string s;
    cin>>s;
    for(auto&c:s)
        c-='0';
    typedef bitset<2003> BIT;
    s=' '+s;
    vector<int>kmp(n+3);
    vector<array<int,2> >nxt(n+3);
    for(int i=1,j=2;i<=n;++i)
    {
        while(j&&s[j+1]!=s[i])
            j=kmp[j];
        if(s[j+1]==s[i])
            ++j;
        kmp[i]=j;
        nxt[i]=nxt[kmp[j]];
        nxt[i-1][s[i]]=j;
    }
    vector<vector<vector<BIT> > >f(n+3,vector<vector<BIT> >(n+2,vector<BIT>(n+3)));
    vector<vector<vector<BIT> > >g(n+3,vector<vector<BIT> >(n+2,vector<BIT>(n+3)));
    f[0][0][0][0]=1;
    for(int i=0;i<n;++i)
    {
        for(int j=0;j<=i;++j)
            for(int k=0;k<n;++k)
            {
                for(int x:{0,1})
                {
                    int p=nxt[k][x];
                    if(p==n)
                    {

                    }
                }
            }
    }
}
void bf()
{
    int n,m;
    cin>>n>>m;
    string s;
    cin>>s;
    int D=0;
    for(int i=0;i<n;++i)
        if(s[i]=='1')
            D|=1<<i;
    for(int ans=1;ans<=15;++ans)
    {
        for(int S=0;S<1<<ans;++S)
        {

            bool flag=0;
            int cnt=0;
            for(int l=0;l<ans;++l)
                for(int d=0;l+d<ans;++d)
                {
                    if((S>>l+d&1)!=(D>>d&1))
                    {
                        if(D>>d&1)
                        {
                            cnt+=ans-(l+d);
//                            if(S==10&&ans==4&&m==9)
//                                cerr<<"BRK "<<l<<' '<<d<<endl;
                        }
                        break;
                    }
                    if(d+1==n)
                    {
                        flag=1;
                        break;
                    }
                    ++cnt;
                }
            if(cnt==m&&flag)
            {
                for(int i=0;i<ans;++i)
                    cout<<(S>>i&1);
                cout<<endl;
                return;
            }
        }
    }
    cout<<"Impossible"<<endl;
}
void Bc()
{

}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
//    cerr<<15*15*(1LL<<15)<<endl;
    int c,t;
    cin>>c>>t;
    if(c<=3)
        while(t--)
            bf();
    else
        while(t--)
            Bc();
    return 0;
}
