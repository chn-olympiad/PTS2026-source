#include<iostream>
#include<vector>
#include<cstring>
using namespace std;
int c,t,n,k;
const int nr=55,kr=2010;
int a[nr];
struct solveA
{
    int b[nr];
    bool ok;
    void solve()
    {
        cin>>n>>k;
        for(int i=1;i<=n;i++)
        {
            char c;
            cin>>c;
            a[i]=c-'0';
        }
        ok=0;
        for(int len=n;len<=15;len++)
        {
            for(int i=0;i<(1<<len);i++)
            {
                for(int j=1;j<=len;j++)b[j]=(i>>j-1)&1;
                bool flag=0;
                int cnt=0;
                for(int l=1;l<=len;l++)
                    for(int r=l;r<=len;r++)
                    {
                        for(int k=l;k<=r;k++)
                        {
                            if(k-l+1>n)break;
                            if(b[k]!=a[k-l+1])
                            {
                                if(b[k]<a[k-l+1])cnt++;
                                break;
                            }
                            if(k==r)
                            {
                                if(r-l+1==n)flag=1;
                                else cnt++;
                            }
                        }
                    }
                if(flag&&cnt==k)
                {
                    ok=1;
                    for(int j=1;j<=len;j++)cout<<b[j];
                    cout<<'\n';
                    break;
                }
            }
            if(ok)break;
        }
        if(!ok)cout<<"Impossible\n";
        // cout<<'\n';
    }
};
struct solveB
{
    bool f[2][nr][kr][2];
    struct node{
        int cnt,sum;bool flag;
        int lstcnt,lstsum;bool lstflag;
    };
    vector<node>v[kr<<5];
    solveB()
    {
        memset(f,0,sizeof(f));
    }
    void output(int i,int j,int p,bool q)
    {
        //cout<<i<<" "<<j<<" "<<p<<" "<<q<<endl;
        if(!i)return;
        for(auto now:v[i])
            if(now.cnt==j&&now.sum==p&&now.flag==q)
            {
                if(now.sum!=now.lstsum)cout<<0;
                else cout<<1;
                output(i-1,now.lstcnt,now.lstsum,now.lstflag);
                return;
            }
    }
    void solve()
    {
        cin>>n>>k;
        for(int i=1;i<=n;i++)
        {
            char c;
            cin>>c;
            a[i]=c-'0';
        }
        if(n==1||k<n*(n+1)/2-1)
        {
            cout<<"Impossible\n";
            return;
        }
        for(int j=0;j<=n;j++)
            for(int p=0;p<=k;p++)
                for(int q=0;q<=1;q++)
                    f[0][j][p][q]=0;
        f[0][0][0][0]=1;
        v[0].push_back({0,0,0,0,0,0});
        bool ok=0;
        for(int i=0;;i++)
        {
            //cout<<i<<endl;
            for(int j=0;j<=n;j++)
                if(f[i&1][j][k][1])
                {
                    ok=1;
                    output(i,j,k,1);
                    cout<<'\n';
                    for(int p=0;p<=i;p++)v[p].clear();
                    break;
                }
            if(ok)break;
            //cout<<i<<endl;
            for(int j=0;j<=n;j++)
                for(int p=0;p<=k;p++)
                    for(int q=0;q<=1;q++)
                        f[i&1^1][j][p][q]=0;
            //cout<<i<<endl;
            for(int j=0;j<=n;j++)
            {
                for(int p=0;p<=k;p++)
                {
                    for(int q=0;q<=1;q++)
                        if(f[i&1][j][p][q])
                        {
                            int ni,nj,np,nq;
                            //0
                            ni=i&1^1,nj=min(j+1,n),np=p+min(j+1,n-1),nq=q|(j+1>=n);
                            if(np<=k&&!f[ni][nj][np][nq])
                            {
                                f[ni][nj][np][nq]=1;
                                v[i+1].push_back((node){nj,np,nq,j,p,q});
                            }
                            //1
                            if(!f[ni][0][p][q])
                            {
                                f[ni][0][p][q]=1;
                                v[i+1].push_back((node){0,p,q,j,p,q});
                            }
                        }
                }
            }
            //cout<<i<<endl;
        }
    }
};
struct solveC
{
    bool f[2][nr][kr][2];
    struct node{
        int cnt,sum;bool flag;
        int lstcnt,lstsum;bool lstflag;
    };
    vector<node>v[kr<<5];
    solveC()
    {
        memset(f,0,sizeof(f));
    }
    void output(int i,int j,int p,bool q)
    {
        if(!i)return;
        for(auto now:v[i])
            if(now.cnt==j&&now.sum==p&&now.flag==q)
            {
                if(j)cout<<1;
                else cout<<0;
                output(i-1,now.lstcnt,now.lstsum,now.lstflag);
                return;
            }
    }
    void solve()
    {
        cin>>n>>k;
        for(int i=1;i<=n;i++)
        {
            char c;
            cin>>c;
            a[i]=c-'0';
        }
        for(int j=0;j<=n;j++)
            for(int p=0;p<=k;p++)
                for(int q=0;q<=1;q++)
                    f[0][j][p][q]=0;
        f[0][0][0][0]=1;
        v[0].push_back({0,0,0,0,0,0});
        bool ok=0;
        for(int i=0;;i++)
        {
            for(int j=0;j<=n;j++)
                if(f[i&1][j][k][1])
                {
                    ok=1;
                    output(i,j,k,1);
                    cout<<'\n';
                    for(int p=0;p<=i;p++)v[p].clear();
                    break;
                }
            if(ok)break;
            for(int j=0;j<=n;j++)
                for(int p=0;p<=k;p++)
                    for(int q=0;q<=1;q++)
                        f[i&1^1][j][p][q]=0;
            bool OR=0;
            for(int j=0;j<=n;j++)
            {
                for(int p=0;p<=k;p++)
                {
                    for(int q=0;q<=1;q++)
                        if(f[i&1][j][p][q])
                        {
                            OR=1;
                            int ni,nj,np,nq;
                            //1
                            ni=i&1^1,nj=min(j+1,n),np=p+(j<n-1?i+1:n-1),nq=q|(j+1>=n);
                            if(np<=k&&!f[ni][nj][np][nq])
                            {
                                f[ni][nj][np][nq]=1;
                                v[i+1].push_back((node){nj,np,nq,j,p,q});
                            }
                            //0
                            np=p+i+1;
                            if(!f[ni][0][np][q])
                            {
                                f[ni][0][np][q]=1;
                                v[i+1].push_back((node){0,np,q,j,p,q});
                            }
                        }
                }
            }
            if(!OR)
            {
                cout<<"Impossible\n";
                for(int p=0;p<=i;p++)v[p].clear();
                return;
            }
        }
    }
};
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    if(c<=3)
    {
        solveA A;
        while(t--)A.solve();
    }
    else if(c<=6)
    {
        solveB B;
        while(t--)B.solve();
    }
    else if(c<=9)
    {
        solveC C;
        while(t--)C.solve();
    }
    return 0;
}
