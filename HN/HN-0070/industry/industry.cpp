#include<bits/stdc++.h>
using namespace std;
#define psb push_back
#define ppb pop_back
using ll=long long;
using pr=pair<ll,ll>;
constexpr long long N=1e5,M=1e5,V=1e18;
long long n,m;
struct 
{
    int to,nxt;
}edge[2*N+5];
int tot,head[N+5],in[N+5];
void ad(int u,int v)
{
    edge[++tot]={v,head[u]};
    head[u]=tot;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	// ios::sync_with_stdio(0);
	// cin.tie(nullptr);
	int c;
    cin>>c;cin>>n;
    for(int i=1;i<=n-1;i++)
    {
        int u,v;
        cin>>u>>v;
        ad(u,v);ad(v,u);
        in[u]++,in[v]++;
    }
    cin>>m;
    if(c<=1)
    {
        int x=0;
        for(int i=1;i<=n;i++)
        {
            if(in[i]>1) 
            {
                x=i;
                break;
            }
        }
        while(m--)
        {
            int s,t,o_x,o_y,r;
            cin>>s>>t>>o_x>>o_y>>r;
            vector<int> X,Y;
            if(o_x==0) X={s};
            else 
            {
                X={s};
                if(s!=t) X.push_back(t);
                if(s!=x&&t!=x) X.push_back(x);
            }    
            if(o_y==0) Y={t};
            else 
            {
                Y={t};
                if(s!=t) Y.push_back(s);
                if(t!=x&&s!=x) Y.push_back(x);
            }
            int ans=0;
            for(auto &i:X)
            {
                for(auto &j:Y)
                {
                    int res=0;
                    if(i==x) res=2-(j==x);
                    else 
                    {
                        if(j==i) res=1;
                        else if(j==x) res=2;
                        else res=3;
                    }
                    if(res<=r) ans++;
                }
            }                    
            cout<<ans<<"\n";
        }
    }
	return 0;
}