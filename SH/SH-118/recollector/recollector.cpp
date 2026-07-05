#include<bits/stdc++.h>
#define int long long
#define N 5005
using namespace std;
const int p=998244353;
int c,T,n,fa[N],cnt[N],len[N],ans,pp;
bool heavy[N],not_leaf[N];
vector<int> e[N];
int qp(int a,int b)
{
	if(b==1) return a;
	int t=qp(a,b>>1);
	if(b&1) return ((t*t)%p*a)%p;
	return (t*t)%p;
}
int inv(int x)
{
	return qp(x,p-2);
}
void dfs(int faa,int now)
{
	fa[now]=faa;
	for(auto to:e[now])
	    if(to!=faa) dfs(now,to);
}
void dfs_len(int faa,int now)
{
	len[now]=1;
	for(auto to:e[now])
	{
		if(to==faa) continue;
		dfs_len(now,to);
		if(heavy[to])
		    len[now]+=len[to];
	}
}
void dfs_pp(int faa,int now)
{
	if(!not_leaf[now]) return;
	int la=0,lb=0;
	for(auto to:e[now])
	{
		if(to==faa) continue;
		if(heavy[to]) la=len[to];
		lb+=len[to];
	}
	pp=((pp*la)%p*inv(lb))%p;
	for(auto to:e[now])
	    if(to!=faa) dfs_pp(now,to);
}
void solve1()
{
	memset(fa,0,sizeof(fa));
	memset(not_leaf,0,sizeof(not_leaf));
	fa[1]=0;
	for(auto to:e[1])
	    dfs(1,to);
	for(int i=1;i<=n;i++)
	    not_leaf[fa[i]]=true;
	for(int i=0;i<(1<<(n-1));i++) 
	{
		memset(cnt,0,sizeof(cnt));
		for(int j=2;j<=n;j++)
		    heavy[j]=i>>(j-2)&1;
		for(int j=2;j<=n;j++)
			if(heavy[j]) cnt[fa[j]]++;
		bool flag=true;
		for(int i=1;i<=n&&flag;i++)
		{
			if(not_leaf[i]&&cnt[i]!=1) flag=false;
			if(!not_leaf[i]&&cnt[i]!=0) flag=false;
		}
		if(!flag) continue;
		//for(int i=1;i<=n;i++)
		    //cout<<heavy[i]<<" ";
		//cout<<"heavy"<<endl;
		for(auto to:e[1])
		    dfs_len(1,to);
		//for(int i=1;i<=n;i++)
		    //cout<<len[i]<<" ";
		//cout<<"len"<<endl;
		pp=1;
		dfs_pp(0,1);
		//cout<<pp<<"pp"<<endl;
		int ans1=0;
		for(int i=1;i<=n;i++)
		{
			int now=i,light=0;
			while(now!=1)
			{
				if(!heavy[now]) light++;
				now=fa[now];
			}
			ans1=(ans1+light)%p;
		}
		ans1=(ans1*pp)%p;
		ans=(ans+ans1)%p;
	}
	cout<<ans<<endl;
}
void solve2()
{
	cout<<0<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--)
    {
		ans=0;
		cin>>n;
		for(int i=1;i<=n;i++)
		    e[i].clear();
		for(int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c<=5)
		    solve1();
		else if(6<=c&&c<=7)
		    solve2();
		else
		    solve1();
	}
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
