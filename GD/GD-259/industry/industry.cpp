#include<bits/stdc++.h>
#define int long long
using namespace std;
const int M=100010,N=18;
int c,n,x,y,m,s,t,ox,oy,r,o,d[M],fa[M],p[M],f[M][N],mx[M],cmx[M],dmx[M],pmx[M],num[M],sz[M];
vector<int> v[M],vx,vy;
void dfs(int x,int l)
{
	d[x]=d[l]+1,fa[x]=l,f[x][0]=l,mx[x]=1;
	for(int i=1;i<N;++i)f[x][i]=f[f[x][i-1]][i-1];
	for(auto y:v[x])
	{
		if(y==l)continue;
		dfs(y,x);
		if(mx[y]+1>mx[x])mx[x]=mx[y]+1,dmx[x]=y;
		else if(mx[y]+1>cmx[x])cmx[x]=mx[y]+1;
	}
}
void dfs1(int x,int l)
{
	pmx[x]=max(pmx[x],pmx[l]+1);
	for(auto y:v[x])
	{
		if(y==l)continue;
		if(dmx[x]==y)pmx[y]=max(pmx[y],max(pmx[x],cmx[x])+1);
		else pmx[y]=max(pmx[y],max(pmx[x],mx[x])+1);
		dfs1(y,x);
	}
}
int lca(int x,int y)
{
	if(d[x]<d[y])swap(x,y);
	for(int i=N-1;i>=0;--i)if(d[f[x][i]]>=d[y])x=f[x][i];
	if(x==y)return x;
	for(int i=N-1;i>=0;--i)
		if(f[x][i]!=f[y][i])
			x=f[x][i],y=f[y][i];
	return f[x][0];
}
void pd(int x,int l)
{
	num[x]=1,sz[x]=1;
	for(auto y:v[x])
	{
		if(y==l)continue;
		pd(y,x);
		num[x]=max(num[x],num[y]+1),sz[x]+=sz[y];
	}
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	std::ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;++i)
	{
		cin>>x>>y,++p[x],++p[y];
		v[x].push_back(y),v[y].push_back(x);
	}
	dfs(1,0);
	dfs1(1,0);
	cin>>m;
	if(c==1)
	{
//		int fl;
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
//			fl=0;
//			if(s==16125&&t==69091&&ox==1&&oy==0&&r==2)fl=1;
			vx.clear(),vy.clear();
			if(!ox)vx.push_back(s);
			if(!oy)vy.push_back(t);
			if(ox)
			{
				if(d[s]<d[t])swap(s,t);
				while(d[s]>d[t])
				{
					vx.push_back(s);
					s=fa[s];
				}
				while(s!=t)
				{
					vx.push_back(s),vx.push_back(t);
					s=fa[s],t=fa[t];
				}
				vx.push_back(s);
			}
			if(!oy);
			else if(ox)vy=vx;
			else
			{
				if(d[s]<d[t])swap(s,t);
				while(d[s]>d[t])
				{
					vy.push_back(s);
					s=fa[s];
				}
				while(s!=t)
				{
					vy.push_back(s),vy.push_back(t);
					s=fa[s],t=fa[t];
				}
				vy.push_back(s);
			}
//			if(fl)
//			{
//				cout<<"!\n";
//				for(auto a:vx)cout<<a<<' ';
//				cout<<'\n';
//				for(auto b:vy)cout<<b<<' ';
//				cout<<'\n';
//				for(auto a:vx)
//					for(auto b:vy)
//						if(a==b)cout<<"1 "<<a<<' '<<b<<'\n';
//						else if(p[a]==n-1&&a!=b)cout<<"2 "<<a<<' '<<b<<'\n';
//						else if(p[b]==n-1)cout<<"2 "<<a<<' '<<b<<'\n';
//						else cout<<"3 "<<a<<' '<<b<<'\n';
//			}
			o=0;
			for(auto a:vx)
				for(auto b:vy)
					if(a==b)o+=(1<=r);
					else if(p[a]==n-1&&a!=b)o+=(2<=r);
					else if(p[b]==n-1)o+=(2<=r);
					else o+=(3<=r);
			cout<<o<<'\n';
		}
		return 0;
	}
	else if(c==2)
	{
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0)cout<<(s==t?1:0)<<'\n';
			else if(ox==1&&oy==1)cout<<(d[s]+d[t]-d[lca(s,t)]*2+1)<<'\n';
			else cout<<"1\n";
		}
		return 0;
	}
	else if(c==3||c==4)
	{
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)cout<<"1\n";
			else if(fa[t]==s&&mx[t]+1>=max(mx[s],pmx[s]))
//			{
//				if(s==38141&&t==5758)
//					cout<<"mx[t]"<<' '<<mx[t]<<" mx[s]"<<mx[s]<<" pmx[s]"<<pmx[s]<<'\n';
				cout<<"1\n";
//			}
			else if(fa[s]==t&&max(pmx[t],((dmx[t]==s)?cmx[t]:mx[t]))+1>=max(mx[s],pmx[s]))cout<<"1\n";
			else cout<<"0\n";
		}
		return 0;
	}
	else if(c==5||c==6)
	{
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			pd(s,0);
			o=1;
			for(int i=1;i<=n;++i)if(num[i]>num[t]||(num[i]==num[t]&&sz[i]>sz[t]))++o;
			if(o<=r)cout<<"1\n";
			else cout<<"0\n";
		}
		return 0;
	}
	else
	{
		while(m--)
		{
			cin>>s>>t>>ox>>oy>>r;
			if(ox&&oy)cout<<(d[s]+d[t]-d[lca(s,t)]*2+1)<<'\n';
			else cout<<"1\n";
		}
		return 0;
	}
	return 0;
}
