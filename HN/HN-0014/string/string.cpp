#include<bits/stdc++.h>
using namespace std;
const int N=210;
string s;
int nxt[N];
bitset<3010> f[410][N][2];
int n,m;
namespace work1
{
    int f[3010],pre[3010];
    int calc(int x)
    {
        if(x<n) return x*(x+1)/2;
        else return n*(n-1)/2+(x-n+1)*(n-1);
    }
    void dfs(int x)
    {
        if(x==calc(pre[x]))
        {
            for(int i=1;i<=pre[x];i++) cout<<0;
            return ;
        }
        dfs(x-calc(pre[x]));
        cout<<1;
        for(int i=1;i<=pre[x];i++) cout<<0;
    }
    void main()
    {
        if(n==1||n*(n+1)/2-1>m)
        {
            cout<<"Impossible\n";
            return ;
        }
        memset(f,0x3f,sizeof(f));
        for(int i=n;calc(i)<=m;i++) f[calc(i)]=i,pre[calc(i)]=i;
        for(int i=0;i<=m;i++)
            for(int j=1;i+calc(j)<=m;j++)
                if(f[i+calc(j)]>f[i]+j+1)
                {
                    f[i+calc(j)]=f[i]+j+1;
                    pre[i+calc(j)]=j;
                }
        if(f[m]>1e9)
        {
            cout<<"Impossible\n";
            return ;
        }
        dfs(m),cout<<'\n';
    }
}
int a[210][2],b[210][2];
namespace work2
{
    void main(int len,int p,int q)
    {
        auto calc=[&](int p,int x)
        {
            if(x==n) return n-1;
            if(s[x+1]=='1') return len-p+1;
            else return x;
        };
        bool flag=1;
        string ans="";
        for(int i=len;i;i--)
        {
            memset(a,0,sizeof(a));
            memset(b,0,sizeof(b));
            for(int j=0;j<=n;j++)
                for(int o2=0;o2<2;o2++)
                {
                    a[j][o2]=a[nxt[j]][o2],b[j][o2]=b[nxt[j]][o2];
                    if(s[j+1]!=o2+'0') a[j][o2]+=calc(i-j,j);
                    else b[j][o2]=j+1;
                }
            Begin:;
            for(int j=0;j<=n;j++)
                for(char o2='0';o2<='1';o2++)
                    {
                        int sum=a[j][o2-'0'];
                        int k=b[j][o2-'0'];
                        if(k==p&&sum<=q&&f[i-1][j][flag][q-sum])
                        {
                            ans+=o2,p=j,q-=sum;
                            goto End;
                        }
                    }
            assert(p==n&&flag);
            flag=0;
            goto Begin;
            End:;
        }
        reverse(ans.begin(),ans.end());
        cout<<ans<<'\n';
    }
}
void run()
{
    cin>>n>>m;
    cin>>s;
    if(find(s.begin(),s.end(),'1')==s.end())
        return work1::main();
    s=' '+s+' ';
    for(int i=2,j=0;i<=n;i++)
    {
        while(j&&s[j+1]!=s[i]) j=nxt[j];
        if(s[j+1]==s[i]) j++;
        nxt[i]=j;
    }
    for(int len=n;len<=400;len++) //枚举长度
    {
        auto calc=[&](int p,int x)
        {
            if(x==n) return n-1;
            if(s[x+1]=='1') return len-p+1;
            else return x;
        };
        f[0][0][0]=1;
        for(int i=1;i<=len;i++)
        {
            for(int j=0;j<=n;j++) 
                for(int o=0;o<2;o++)
                    f[i][j][o].reset();
            memset(a,0,sizeof(a));
            memset(b,0,sizeof(b));
            for(int j=0;j<=n;j++)
                for(int o2=0;o2<2;o2++)
                {
                    a[j][o2]=a[nxt[j]][o2],b[j][o2]=b[nxt[j]][o2];
                    if(s[j+1]!=o2+'0') a[j][o2]+=calc(i-j,j);
                    else b[j][o2]=j+1;
                }
            for(int j=0;j<=n;j++)
                for(char o2='0';o2<='1';o2++)
                    for(int o=0;o<2;o++)  
                    {
                        int sum=a[j][o2-'0'];
                        int k=b[j][o2-'0'];
                        f[i][k][o]|=f[i-1][j][o]<<sum;
                    }
            f[i][n][1]|=f[i][n][0],f[i][n][0].reset();
        }
        for(int j=0;j<=n;j++)
        {
            int k=j,sum=0;
            while(k) sum+=calc(len-k+1,k),k=nxt[k];
            if(sum>m) continue;
            if(f[len][j][1][m-sum])
                return work2::main(len,j,m-sum);
        }
    }
    cout<<"Impossible\n";
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) run();
    return 0;
}