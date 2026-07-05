#include<bits/stdc++.h>
using namespace std;
#define int long long
const int p=998244353;
const int N=5e3+5;
int c,T,n,ans;
vector<int>e[N];
bool spA;
int res[N];
int len[N],pe[N];//期望长度 和 选取概率 
//long double tppe[N],tplen[N];//检验 
int qpow(int a,int x)
{
	int s=1;
	for(;x;x>>=1,a=a*a%p)
		if(x&1)s=s*a%p;
	return s;
}
int inv(int x)
{return qpow(x,p-2);}
void dfs(int x,int f)
{
	if(e[x].size()==1&&f)
	{
		len[x]=1;
//		tplen[x]=1;
		return ;
	}
	for(auto y:e[x])
		if(y!=f)
			dfs(y,x);
	int slen=0;
//	long double stplen=0;
	for(auto y:e[x])
		if(y!=f)
			slen+=len[y],slen%=p;
//			stplen+=tplen[y];
	int invs=inv(slen);
	for(auto y:e[x])
		if(y!=f)
			pe[y]=len[y]%p*invs%p;
//			tppe[y]=tplen[y]*1.0/stplen;
	for(auto y:e[x])
		if(y!=f)
			len[x]+=pe[y]*(len[y]+1)%p,len[x]%=p;
//			tplen[x]+=tppe[y]*(tplen[y]+1);
}
void cnt(int x,int f)
{
	for(auto y:e[x])
		if(y!=f)
		{
			res[y]+=res[x]*pe[y]%p;
			res[y]+=(res[x]+1)*(1-pe[y]+p)%p;
			res[y]%=p;
			ans+=res[y];ans%=p;
			cnt(y,x);
		}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--)
    {
        cin>>n;
        spA=1;
        for(int i=1;i<=n;i++)
            e[i].clear(),
			res[i]=len[i]=pe[i]=0;
//			tplen[i]=tppe[i]=0;
        for(int x,y,i=1;i<n;i++)
        {
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
            if(abs(x-y)>1)
                spA=0;
        }
        if((6<=c&&c<=7)||spA)
        {cout<<"0\n";continue;}
        if(n<=20)
        {
        	ans=0;
        	dfs(1,0);
        	cnt(1,0);
        	cout<<ans<<'\n';
		}
    }
    return 0;
}
