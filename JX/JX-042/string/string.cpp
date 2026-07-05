#include<bits/stdc++.h>
#define DEBUG
#ifdef DEBUG
#define perr(...) fprintf(stderr,__VA_ARGS__)
#else
#define perr(...) void(0)
#endif
using namespace std;
const int mn=55,mk=2005;
int n,k;
char s[mn];
int pi[mn],fr[mn];
int pre[mn][2];
int dtp[mn];
int f[mk][mn][305][2];
int chs[mk][mn][305][2];
struct cur
{
    int k,cpos,prev,op;
}fpre[mk][mn][305][2];
queue<cur>q;
void otp(cur t)
{
    if(!f[t.k][t.cpos][t.prev][t.op])return;
    otp(fpre[t.k][t.cpos][t.prev][t.op]);
    putchar('0'+chs[t.k][t.cpos][t.prev][t.op]);
}
void solve()
{
    scanf("%d %d",&n,&k);
    scanf("%s",s+1);
    memset(f,0x3f,sizeof(f));
    for(int i=2;i<=n;i++)
    {
        int t=pi[i-1];
        while(t && s[t+1]!=s[i])t=pi[t];
        if(s[t+1]==s[i])++t;
        pi[i]=t;
    }
    for(int i=0;i<=n;i++)
    {
        dtp[i]=0;
        fr[i]=0;
        int t=i;
        while(1)
        {
            if(s[t+1]=='1')++dtp[i];
            if(!t)break;
            t=pi[t];
            ++fr[i];
        }
    }
    --fr[n];
    for(int i=0;i<=n;i++)
    {
        int t=i;
        while(t && s[t+1]!='0')t=pi[t];
        if(s[t+1]=='0')++t;
        pre[i][0]=t;
        t=i;
        while(t && s[t+1]!='1')t=pi[t];
        if(s[t+1]=='1')++t;
        pre[i][1]=t;
        // printf("%d\n",pre[i][1]);
        // printf("%d\n",pre[i][1]);
    }
    f[0][0][0][0]=0;
    while(!q.empty())q.pop();
    q.push({0,0,0,0});
    
    while(!q.empty())
    {
        cur t=q.front();
        q.pop();
        // if(t.k>k)continue;
        // if(t.op)perr("imhere!!!\n\n");
        int dis=f[t.k][t.cpos][t.prev][t.op];
        // perr("%d %d %d %d %d\n",t.k,t.cpos,t.prev,t.op,dis);
        if(t.k==k && t.op)
        {
            // printf("%d\n",f[t.k][t.cpos][t.prev][t.op]);
            otp(t);
            puts("");
            return;
        }
        //choose 0
        int npos=pre[t.cpos][0];
        int nprev=t.prev+dtp[t.cpos];
        int nk=t.k+nprev+fr[npos];
        int nop=(t.op || npos==n);
        // perr("new = %d %d %d %d\n",nk,npos,nprev,nop);
        // if(nk==k && nop)
        // {
        //     otp(t);
        //     puts("0");
        //     return;
        // }
        if(nk<=k)
        {
            if(f[nk][npos][nprev][nop]>dis+1)
            {
                f[nk][npos][nprev][nop]=dis+1;
                chs[nk][npos][nprev][nop]=0;
                fpre[nk][npos][nprev][nop]=t;
                q.push({nk,npos,nprev,nop});
            }
        }
        npos=pre[t.cpos][1];
        nprev=t.prev;
        nk=t.k+nprev+fr[npos];
        nop=(t.op || npos==n);
        // if(nk==k && nop)
        // {
        //     otp(t);
        //     puts("1");
        //     return;
        // }
        // perr("new = %d %d %d %d\n",nk,npos,nprev,nop);
        if(nk<=k)
        {
            if(f[nk][npos][nprev][nop]>dis+1)
            {
                f[nk][npos][nprev][nop]=dis+1;
                chs[nk][npos][nprev][nop]=1;
                fpre[nk][npos][nprev][nop]=t;
                q.push({nk,npos,nprev,nop});
            }
        }
    }
    puts("Impossible");
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;
    scanf("%*d %d",&T);
    while(T--)
    {
        solve();
        // perr("\n");
    }
}