#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
template<typename T>void read(T &x)
{
    x=0;char ch=getchar();
    int f=1;
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') f=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+ch-'0';
    x*=f;
}
template<typename T>void write(T x)
{
    if(x<0)
    {
        putchar('-');
        x=-x;
    }
    if(x>9) write(x/10);
    putchar(x%10+'0');
}
template<typename T>void writeln(T x){write(x);putchar('\n');}
template<typename T>void writesp(T x){write(x);putchar(' ');}
namespace subA
{

    const int N=105;
    int n,k;
    int a[N],b[N];
    bool check(int s,int m)
    {
        for(int i=0;i<m;i++) b[i+1]=((s>>i)&1);
        bool fl=0;
        for(int i=1;i+n-1<=m;i++)
        {
            bool sm=1;
            for(int j=1;j<=n;j++) 
                if(a[j]!=b[i+j-1])
                    sm=0;
            fl|=sm;
        }
        // for(int i=1;i<=n;i++) cout<<a[i];cout<<endl;
        // for(int i=1;i<=m;i++) cout<<b[i];cout<<endl;
        // cout<<fl<<endl;
        if(!fl) return 0;
        int res=0;
        for(int i=1;i<=m;i++)
        {
            bool sm=1;
            for(int j=i;j<=m;j++)
            {
                if(a[j-i+1]<b[j]&&sm) break;
                if(a[j-i+1]>b[j]) sm=0;
                if(sm&&j-i+1<n) res++;
                if(!sm) res++;
            }
        }
        // cout<<res<<endl;
        if(res==k) return 1;
        else return 0;
    }
    void solve()
    {
        read(n);read(k);
        for(int i=1;i<=n;i++)
        {
            char ch;
            cin>>ch;
            // cout<<"ch"<<ch<<endl;
            a[i]=ch-'0';
        }
        for(int i=n+1;i<=N-5;i++) a[i]=-1;
        // check(10,4);
        // exit(0);
        bool fl=0;
        int m;
        for(m=n;m<=15;m++)
        {
            for(int s=0;s<(1<<m);s++)
            {
                fl|=check(s,m);
                if(fl) break;
            }
            if(fl) break;
        }
        if(!fl) puts("Impossible");
        else 
        {
            for(int i=1;i<=m;i++) write(b[i]);putchar('\n');
        }
        // exit(0);
    }

}
namespace subB
{
    const int N=55,K=2005;
    const int INF=1061109567;
    struct node
    {
        int i,j,fl;
    };
    int dp[K][N][2];
    node fr[K][N][2];
    int b[K];
    int n,k;
    void solve()
    {
        read(n);read(k);
        for(int i=1;i<=n;i++)
        {
            char ch;
            cin>>ch;
        }
        memset(dp,0x3f,sizeof(dp));
        queue<node> q;
        dp[0][0][0]=0;
        q.push((node){0,0,0});
        node ans;
        bool FL=0;
        while(!q.empty())
        {
            node z=q.front();q.pop();
            if(z.i==k&&z.fl==1)
            {
                FL=1;
                ans=z;
                break;
            }
            int i=z.i,j=z.j,fl=z.fl;
            int nwi,nwj,nwfl;
            nwi=i;nwj=0;nwfl=fl;
            // cout<<i<<" "<<j<<" "<<fl<<" "<<dp[i][j][fl]<<endl;
            if(dp[nwi][nwj][nwfl]==INF)
            {
                // cout<<nwi<<" "<<nwj<<" "<<nwfl<<" "<<i<<" "<<j<<" "<<fl<<" "<<dp[i][j][fl]+1<<endl;
                dp[nwi][nwj][nwfl]=dp[i][j][fl]+1;
                fr[nwi][nwj][nwfl]=z;
                q.push((node){nwi,nwj,nwfl});
            }
            nwj=min(n,j+1);nwi=i+min(n-1,nwj);nwfl=fl|(nwj==n);
            if(nwi<=k&&dp[nwi][nwj][nwfl]==INF)
            {
                // cout<<nwi<<" "<<nwj<<" "<<nwfl<<" "<<i<<" "<<j<<" "<<fl<<" "<<dp[i][j][fl]+1<<endl;
                dp[nwi][nwj][nwfl]=dp[i][j][fl]+1;
                fr[nwi][nwj][nwfl]=z;
                q.push((node){nwi,nwj,nwfl});
            }
        }
        // cout<<"**"<<FL<<endl;
        if(!FL)
        {
            puts("Impossible");
            return ;
        }
        int len=1,clen=dp[ans.i][ans.j][ans.fl];
        while(len<=clen)
        {
            if(ans.j==0) b[len]=1;
            else b[len]=0;
            ++len;
            ans=fr[ans.i][ans.j][ans.fl];
        }
        for(int i=1;i<=clen;i++) write(b[i]);putchar('\n');
        // exit(0);
    }
}
namespace subC
{
    const int M=205,N=55,K=2005;
    const int INF=1061109567;
    struct node
    {
        int len,i,j,fl;
    };
    bool dp[M][K][N][2];
    node fr[M][K][N][2];
    int b[K];
    int n,k;
    void solve()
    {
        read(n);read(k);
        for(int i=1;i<=n;i++)
        {
            char ch;
            cin>>ch;
        }
        memset(dp,0,sizeof(dp));
        dp[0][0][0][0]=1;
        node ans;
        int clen;
        bool FL=0;
        for(int len=0;len<=200&&!FL;len++)
            for(int i=0;i<=k&&!FL;i++)
                for(int j=0;j<=n&&!FL;j++)
                    for(int fl=0;fl<=1;fl++)
                    {
                        if(!dp[len][i][j][fl]) continue;
                        node z=(node){len,i,j,fl};
                        int nwlen,nwi,nwj,nwfl;
                        nwlen=len+1;
                        nwi=i+nwlen;nwj=0;nwfl=fl;
                        // cout<<i<<" "<<j<<" "<<fl<<" "<<dp[i][j][fl]<<endl;
                        if(nwi<=k)
                        {
                            // cout<<nwlen<<" "<<nwi<<" "<<nwj<<" "<<nwfl<<" "<<len<<" "<<i<<" "<<j<<" "<<fl<<endl;
                            dp[nwlen][nwi][nwj][nwfl]=1;
                            fr[nwlen][nwi][nwj][nwfl]=z;
                        }
                        nwlen=len+1;nwj=min(n,j+1);nwfl=fl|(nwj==n);
                        if(nwj==n) nwi=i+n-1;
                        else nwi=i+nwlen;
                        if(nwi<=k)
                        {
                            // cout<<nwlen<<" "<<nwi<<" "<<nwj<<" "<<nwfl<<" "<<len<<" "<<i<<" "<<j<<" "<<fl<<endl;
                            dp[nwlen][nwi][nwj][nwfl]=1;
                            fr[nwlen][nwi][nwj][nwfl]=z;
                        }
                        if(fl&&i==k)
                        {
                            ans=z;
                            FL=1;
                            clen=len;
                            break;
                        }
                    }
        // cout<<"**"<<FL<<endl;
        if(!FL)
        {
            puts("Impossible");
            return ;
        }
        int len=1;
        while(len<=clen)
        {
            if(ans.j==0) b[len]=0;
            else b[len]=1;
            ++len;
            ans=fr[ans.len][ans.i][ans.j][ans.fl];
        }
        for(int i=1;i<=clen;i++) write(b[i]);putchar('\n');
        // exit(0);
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int cid,T;
    read(cid);read(T);
    if(cid<=3) while(T--) subA::solve();
    else if(cid<=6) while(T--) subB::solve();
    else if(cid<=9) while(T--) subC::solve();
    return 0;
}