#include <bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define fi first
#define se second
const int maxn=2010;
bool Mbe;
int cid,tc,n,k,c1,c2,tmpL;
char s[maxn],ans[maxn];
int id[210][210][2],tot,val[maxn],ok[maxn];//tot<=1500,val:contrib
pii info[maxn];
vector<pii> v[maxn],rv[maxn];//build DFA
bitset<2010> f[maxn][1500];
inline int read()
{
    int x=0,f=1;char ch=getchar();
    while(ch<'0' || ch>'9')
    {
        if(ch=='-')f=-f;
        ch=getchar();
    }
    while(ch>='0' && ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*f;
}
inline void write(int x)
{
    if(x>=10)write(x/10);
    putchar(x%10+'0');
}
inline int calc(int len)
{
    int res=0,fl=0;
    for(int i=1;i<=len;i++)
    {
        int ed=i;
        while(ed<=len && (ed-i+1)<=n && ans[ed]==s[ed-i+1]-'0')ed++;
        res+=min(ed-i,n-1);
        if(ed-i==n)fl=1;
        if(ed<=len && (ed-i+1)<=n && ans[ed]<s[ed-i+1]-'0')res+=(len-ed+1);
        //printf("i %d,res %d\n",i,res-pres);
    }
    if(!fl)return -1;
    return res;
}
inline void Sub1()
{
    for(int i=1;i<=15;i++)
    {
        for(int st=0;st<(1<<i);st++)
        {
            for(int j=1;j<=i;j++)ans[j]=(st>>(j-1))&1;
            if(calc(i)==k)
            {
                for(int j=1;j<=i;j++)putchar(ans[j]+'0');
                puts("");return;
            }
        }
    }
    puts("Impossible");
}
bool Med;
inline int getval(int id,int len)
{
    int p=info[id].fi,q=info[id].se,res=0;
    if(!c2)return min(c1-1,p);
    if(p<c1)return p;
    if(p>c1)return len;
    if(c1!=0)
    {
        res+=(c1-1);
        if(c2!=0)res++;
    }
    if(q<c2)res+=(len-p);
    else res+=((c2==0)?0:(c2-1));
    return res;
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    //cerr<<fixed<<setprecision(3)<<abs(&Mbe-&Med)/1048576.0<<"MB\n";
    cid=read();tc=read();
    while(tc--)
    {
        n=read();k=read();scanf("%s",s+1);
        if(1<=cid && cid<=3){Sub1();continue;}
        c1=0,c2=0;
        for(int i=1;i<=n;i++)
        {
            if(s[i]=='0')c1++;
            else c2++;
        }
        tot=0;memset(id,0,sizeof(id));
        for(int i=0;i<=c1+1;i++)
        {
            for(int j=0;j<=c2+1;j++)for(int fl=0;fl<2;fl++)id[i][j][fl]=++tot,info[tot]=make_pair(i,j),ok[tot]=fl;
        }
        //getnxt
        //for(int i=1;i<=tot;i++)printf("state id %d,i %d,j %d,fl %d\n",i,info[i].fi,info[i].se,ok[i]);
        for(int i=1;i<=tot;i++)v[i].clear(),rv[i].clear();
        for(int i=0;i<=c1+1;i++)
        {
            for(int j=0;j<=c2+1;j++)
            {
                for(int fl=0;fl<2;fl++)
                {
                    int xx=id[i][j][fl];
                    //add0
                    int ni=min(i+1,c1+1),nj=j,nfl=fl|(ni==c1 && nj>=c2);
                    int nxt=id[ni][nj][nfl];assert(nxt);
                    v[xx].push_back(make_pair(nxt,0));
                    rv[nxt].push_back(make_pair(xx,0));//printf("edge %d %d\n",xx,nxt);
                    //add1
                    ni=0,nj=((i==0)?(min(j+1,c2+1)):1),nfl=fl|(ni==c1 && nj>=c2);
                    nxt=id[ni][nj][nfl];assert(nxt);
                    v[xx].push_back(make_pair(nxt,1));
                    rv[nxt].push_back(make_pair(xx,1));//printf("edge %d %d\n",xx,nxt);
                }
            }
        }
        for(int i=0;i<maxn;i++)for(int id=1;id<=tot;id++)f[i][id].reset();
        f[0][1].set(0);//(0,0,0);
        int M=-1,ed=-1;
        for(int i=0;i<=2000;i++)//len
        {
            for(int id=1;id<=tot;id++)
            {
                if(!f[i][id].count())continue;
                for(auto nw:v[id])
                {
                    int nxt=nw.fi,delt=getval(nxt,i+1);
                    f[i+1][nxt]|=(f[i][id]<<delt);
                }
            }
            for(int id=1;id<=tot;id++)if(ok[id] && f[i+1][id].test(k)){M=i+1,ed=id;break;}
            if(M!=-1)break;
        }
        if(M==-1){puts("Impossible");continue;}
        //printf("min len %d\n",M);
        for(int i=1;i<=tot;i++)sort(rv[i].begin(),rv[i].end(),[&](pii A,pii B){return A.se<B.se;});
        int tt=0,ss=k,prem=M;
        while(M)
        {
            int nxt=-1,delt=getval(ed,M);assert(ss>=delt);
            for(auto nw:rv[ed])
            {
                if(f[M-1][nw.fi].test(ss-delt))
                {
                    ss-=delt;nxt=nw.fi;//printf("from %d to %d\n",nxt,ed);
                    ans[++tt]=nw.se;break;
                }
            }
            assert(nxt!=-1);ed=nxt;M--;
        }
        assert(tt==prem);for(int i=1;i<=tt;i++)putchar(ans[i]+'0');
        //printf("calc:%d\n",calc(tt));
        assert(calc(tt)==k);puts("");
    }
    return 0;
}
/*
0 1
7 1993
1111111
*/
