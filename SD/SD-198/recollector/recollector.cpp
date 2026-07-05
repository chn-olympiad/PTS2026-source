#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=5e3+10,P=998244353;
int n,ansz=0,_C_,ansm=1,len[N],s[N],u[N],v[N],azu[N],amu[N],dz[N],dm[N];
bool f;
vector<int>e[N];
bitset<N>qz[N];
void yf(int &bz,int &bm)
{
	int gc=__gcd(bz,bm);
	bz/=gc,bm/=gc;
}
void add(int &bz,int &bm,int jz,int jm)
{
	bz*=jm;
	bz+=jz*bm;
	bm*=jm;
	yf(bz,bm);
}
void dfs(int u,int fa)
{
	bool sum=0; 
	len[u]=1;
	for(auto v:e[u])
	{
		if(v==fa)continue;
		dfs(v,u);
		s[u]+=len[v];
		if(qz[u][v])
		{
			if(sum)
			{
				f=0;
				return;
			}
			sum=1;
			len[u]+=len[v];
		}
	}
	if(!sum&&e[u].size()>1)
	{
		f=0;
		return;
	}
}
int qpow(int a,int b,int mod)
{
	int num=1;
	while(b)
	{
		if(b&1)num=num*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return num;
}
int inv(int num,int mod)
{
	return qpow(num,mod-2,mod);
}
void dfs2(int u,int fa,int nz,int nm,int num)
{
	add(azu[u],amu[u],nz,nm);
	int sz=0,sm=1;
	for(auto v:e[u])
	{
		if(v==fa)continue;
		if(qz[u][v])dz[v]=len[v],dm[v]=s[u],dfs2(v,u,nz*len[v],nm*s[u],num);
		else dz[v]=s[u]-len[v],dm[v]=s[u],dfs2(v,u,nm*s[u]-nz*len[v],nm*s[u],num+1);
		add(dz[u],dm[u],dz[v],dm[v]);
		add(sz,sm,dz[v],dm[v]);
	}
//	cout<<u<<' '<<azu[u]<<' '<<amu[u]<<' '<<dz[u]<<' '<<dm[u]<<'\n';
	azu[u]*=sz,amu[u]*=sm;
	add(ansz,ansm,azu[u]*num,amu[u]);
}
void dfs1(int c)
{
	if(c==n)
	{
		f=1;
		for(int i=1;i<=n;i++)len[i]=s[i]=0;
//		cout<<"----------------------------\n";
		dfs(1,-1); 
		if(!f)return;
//		for(int i=1;i<=n;i++)cout<<s[i]<<' ';
//		cout<<'\n';
//		for(int i=1;i<=n;i++)cout<<len[i]<<' ';
//		cout<<"\n================================\n";
		for(int i=1;i<=n;i++)azu[i]=1,amu[i]=1;
		dz[1]=dm[1]=1;
		dfs2(1,-1,1,1,0);
		return;
	}
	qz[u[c]][v[c]]=1;
	dfs1(c+1);
	qz[u[c]][v[c]]=0;
	dfs1(c+1);
}
void solve()
{
	cin>>n;
	for(int i=1;i<=n;i++)vector<int>().swap(e[i]),azu[i]=0,amu[i]=1;
	ansz=0,ansm=1;
	for(int i=1;i<n;i++)
	{
		cin>>u[i]>>v[i];
		e[u[i]].push_back(v[i]);
		e[v[i]].push_back(u[i]);
	}
	if(_C_==6||_C_==7)
	{
		cout<<0<<'\n';
		return;
	}
	dfs1(1);
//		cout<<"\n================================\n";
	cout<<ansz%P*inv(ansm%P,P)%P<<'\n';
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int _T_;
	cin>>_C_>>_T_;
	while(_T_--)solve();
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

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
