#include <bits/stdc++.h>
#define For(e,e1,e2) for(int e=(e1);e<=(e2);e++)
#define For_(e,e1,e2) for(int e=(e1);e<(e2);e++)
#define Rof(e,e1,e2) for(int e=(e2);e>=(e1);e--)
#define Rof_(e,e1,e2) for(int e=(e2);e>(e1);e--)
#define LL long long
#define ULL unsigned long long
#define DB double
#define cint const int
#define cLL const long long
#define exc(e) if(e) continue
#define stop(e) if(e) break
#define ret(e) if(e) return 
#define vct vector
#define pb push_back
#define sz(ev) ((int)ev.size())
#define all(ev) ev.begin(),ev.end()
#define ft first
#define sc second
#define x0 __xx00__
#define x1 __xx11__
#define y0 __yy00__
#define y1 __yy11__
using namespace std;

void get_max(int &w1,cint w2)
{
    if(w2>w1) w1=w2;
}
void get_min(int &w1,cint w2)
{
    if(w2>w1) w1=w2;
}

void main_init()
{

}

cint N=210,M=3010,inf=1e9,L=1.02e6;
int n,m;
char s[N];
int z[N],c2[N];
array <int,2> c[N],z2[N];
vct <int> f[2][M][M];
vct <ULL> pre[2][M][M];
void st(int o,int i,int j)
{
    ret(!f[o][i][j].empty());
    f[o][i][j].resize(n+1,inf);
    pre[o][i][j].resize(n+1);
}
char as[L];
ULL encd(int ck,int i,int j,int k,int o)
{
    // 1 14 14 10 1
    // 0 1 15 29 39
    return (((ULL)ck)|(((ULL)i)<<1)|(((ULL)j)<<15)|(((ULL)k)<<29)|(((ULL)o)<<39));
}
int gt(ULL &w,int w1,int w2)
{
    return (int)((w>>w1)&((((ULL)1)<<w2)-1));
}
array <int,5> decd(ULL w)
{
    return (array<int,5>){gt(w,0,1),gt(w,1,14),gt(w,15,14),gt(w,29,10),gt(w,39,1)};
}
void main_solve()
{
    scanf("%d%d%s",&n,&m,s+1); s[n+1]=0;
    z[0]=z[1]=0;
    c[0]=(array<int,2>){0,0};
    for(int i=2,j=0;i<=n;i++)
    {
        while(j&&s[j+1]!=s[i]) j=z[j];
        if(s[j+1]==s[i]) j++;
        z[i]=j;
    }
    For(i,0,n)
    {
        c[i]=c[z[i]];
        if(i!=n) c[i][s[i+1]-'0']++;
    }
    c2[0]=0;
    For(i,1,n)
        c2[i]=c2[z[i]]+(i!=n);
    For(i,0,n) For(o,0,1)
    {
        int j=i;
        while(j&&s[j+1]!=o+'0') j=z[j];
        if(s[j+1]==o+'0') j++;
        z2[i][o]=j;
    }
    // For(i,0,n) printf("%d,%d %d,%d\n",z2[i][0],z2[i][1],c[i][0],c[i][1]);
    For(o,0,1) For(i,0,m) For(j,0,i) f[o][i][j].clear();
    st(0,0,0); f[0][0][0][0]=0;
    // int CNT=0;
    For(i,0,m) For(j,0,i) For(ck,0,1) if(!f[ck][i][j].empty())
    {
        // CNT=0;
        For(rd,0,!j)
        For(k,0,n)
        {
            int &w=f[ck][i][j][k];
            exc(w>=inf);
            // CNT++;
            For(o,0,1)
            {
                int j2=j+(o?0:c[k][1]),k2=z2[k][o],i2=i+j2+c2[k2],ck2=(ck|(k2==n));
                exc(i2>m);
                st(ck2,i2,j2);
                int &w2=f[ck2][i2][j2][k2];
                if(w2>w+1)
                {
                    w2=w+1;
                    pre[ck2][i2][j2][k2]=encd(ck,i,j,k,o);
                }
            }
        }
        // if(CNT) printf("%d,%d CNT=%d\n",i,j,CNT);
    }
    // printf("%lf\n",(DB)CNT/m/m);
    int len=inf;
    array <int,4> pos={0,0,0,0};
    For(j,0,m) if(!f[1][m][j].empty()) For(k,0,n) if(f[1][m][j][k]<len)
    {
        len=f[1][m][j][k];
        pos={1,m,j,k};
    }
    if(len==inf)
    {
        printf("Impossible\n");
        return ;
    }
    as[len+1]=0;
    Rof(i,1,len)
    {
        array <int,5> t=decd(pre[pos[0]][pos[1]][pos[2]][pos[3]]);
        // printf("%d,%d,%d,%d\n",pos[0],pos[1],pos[2],pos[3]);
        as[i]=t[4]+'0',pos=(array<int,4>){t[0],t[1],t[2],t[3]};
    }
    printf("%s\n",as+1);
    return ;
    int sum=0;
    For(i,1,len)
    {
        For(j,i,len)
            if(as[j]!=s[j-i+1])
            {
                if(as[j]<s[j-i+1]) sum+=(len-j+1);
                break;
            }
            else if(j-i+1!=n) sum++;
    }
    assert(sum==m);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    main_init();
    int _tid,_; scanf("%d%d",&_tid,&_); while(_--)
        main_solve();
    return 0;
}