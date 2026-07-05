#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c,n,m,q,zs[100005],ga[100005],sz[100005],dad[100005],dep[100005],f[100005],g[100005],fid[100005];
vector<ll> v[100005];
void dfs1(ll id,ll fa)
{
	dad[id]=fa;
	sz[id]=1;
	for(ll i=0;i<v[id].size();i++)
	{
		ll son=v[id][i];
		if(son==fa) continue;
		dfs1(son,id);
		sz[id]+=sz[son];
		if(sz[son]>sz[zs[id]]) zs[id]=son;
	}
	return;
}
void dfs2(ll id,ll fa,ll tp)
{
	dep[id]=dep[fa]+1;
	ga[id]=tp;
	if(zs[id]==0) return;
	dfs2(zs[id],id,tp);
	for(ll i=0;i<v[id].size();i++)
	{
		ll son=v[id][i];
		if(son==fa||son==zs[id]) continue;
		dfs2(son,id,son);
	}
	return;
}
ll lca(ll x,ll y)
{
	while(ga[x]!=ga[y])
	{
		if(dep[ga[x]]<dep[ga[y]]) swap(x,y);
		x=dad[ga[x]];
	}
	if(dep[x]<dep[y]) swap(x,y);
	return y;
}
void dfs(ll id,ll fa)
{
	f[id]=1;
	for(ll i=0;i<v[id].size();i++)
	{
		ll son=v[id][i];
		if(son==fa) continue;
		dfs(son,id);
		if(f[son]+1>f[id])
		{
			fid[id]=son;
			g[id]=f[id];
			f[id]=f[son]+1;
		}
		else g[id]=max(g[id],f[son]+1);
	}
	return;
}
void dfss(ll id,ll fa)
{
	ll x;
	if(id!=1)
	{
		if(fid[fa]!=id) x=f[fa]+1;
		else x=max(f[fa]-1,g[fa]+1);
		if(x>f[id])
		{
			fid[id]=fa;
			g[id]=f[id];
			f[id]=x;
		}
		else g[id]=max(f[id],g[id]);
	}
	for(ll i=0;i<v[id].size();i++)
	{
		ll son=v[id][i];
		if(son==fa) continue;
		dfss(son,id);
	}
	return;
}
ll ff(ll s,ll t)
{
	ll x=lca(s,t);
	if(x!=t)
	{
		if(fid[t]!=dad[t]) return f[s]-f[t]+1;
		else return f[s]-g[t]+1;
	}
	for(ll i=0;i<v[t].size();i++)
	{
		ll son=v[t][i];
		if(son==dad[t]) continue;
		x=lca(son,s);
		if(x==son) break;
	}
	if(fid[t]!=x) return f[s]-f[t]+1;
	else return f[s]-g[t]+1;
}
ll i,j,x,y,s,t,o1,o2,r;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin>>c>>n;
	for(i=1;i<n;i++)
	{
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	dfs1(1,1); dfs2(1,1,1);
	cin>>q;
	if(c==1)
	{
		for(i=1;i<=n;i++) if(v[i].size()==n-1) x=i;
		while(q--)
		{
			cin>>s>>t>>o1>>o2>>r;
			//cout<<s<<" "<<t<<" "<<o1<<" "<<o2<<" "<<r<<":";
			if(s==t)
			{
				cout<<"1\n";
				continue;
			}
			if(s==x||t==x)
			{
				if(r==1) cout<<o1+o2<<"\n";
				else cout<<(1+o1)*(1+o2)<<"\n";
				continue;
			}
			if(o1&&o2)
			{
				if(r==1) cout<<"3\n";
				if(r==2) cout<<"7\n";
				if(r>=3) cout<<"9\n";
				continue;
			}
			if(o1||o2)
			{
				cout<<min(r,3ll)<<"\n";
				continue;
			}
			cout<<(r>=3)<<"\n";
		}
		return 0;
	}
	/*for(i=1;i<=n;i++) cout<<ga[i]<<" ";
	for(i=1;i<=n;i++) for(j=i+1;j<=n;j++) cout<<i<<","<<j<<":"<<lca(i,j)<<"\n";*/
	if(c==2)
	{
		while(q--)
		{
			cin>>s>>t>>o1>>o2>>r;
			if(o1&&o2)
			{
				x=lca(s,t);
				cout<<dep[s]+dep[t]-2*dep[x]+1<<"\n";
			}
			else if(s==t||o1||o2) cout<<"1\n";
			else cout<<"0\n";
		}
		return 0;
	}
	if(c<=11)
	{
		dfs(1,1);
		dfss(1,1);
		while(q--)
		{
			cin>>s>>t>>o1>>o2>>r;
			cout<<(ff(s,t)<=r)<<"\n";
		}
	}
	return 0;
}
