#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using PII=pair<int,int>;
using VI=vector<int>;
#define PB emplace_back
#define PPB pop_back
#define ALL(x) x.begin(),x.end()
#define MP make_pair
#define fi first
#define se second
#define endl '\n'

const int N=100005;
int n,q;

VI g[N];

namespace BF
{
const int _N=2002;

int rnk[_N],pa[_N];

VI des[_N],v[_N];

int dfs(int x,int fa)
{
	int d=0;
	pa[x]=fa;
	for(int y:g[x])
		if(y!=fa)d=max(d,dfs(y,x)+1);
	des[d].PB(x);
	return d;
}
void solve()
{
	while(q--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		
		for(int i=0;i<=n;i++)des[i].clear();
		int mxd=dfs(s,0);
		VI ls;
		for(int i=0;i<=mxd;i++)
		{
			VI cur;
			for(int j=0;j<=i;j++)
				for(int k:des[j])
				{
					v[k].clear();
					if(j==i)sort(ALL(g[k]),[&](int x,int y){return rnk[x]<rnk[y];});
					for(int l:g[k])
						if(l!=pa[k])v[k].PB(n-rnk[l]+1);
				}
			sort(ALL(des[i]),[&](int x,int y){return v[x]>v[y];});
			cur.resize(des[i].size()+ls.size());
			merge(ALL(des[i]),ALL(ls),cur.begin(),[&](int x,int y){return v[x]>v[y];});
			for(int l=0,j;l<cur.size();l++)
			{
				if(!l||v[cur[l]]!=v[cur[l-1]])j=l+1;
				rnk[cur[l]]=j;
				//cerr<<cur[l]<<" "<<j<<endl;
			}
			//for(int j=1;j<=n;j++)cerr<<rnk[j]<<" \n"[j==n];
			ls=move(cur);
		}
		//cerr<<endl;
		cout<<(rnk[t]<=r)<<endl;
	}
	//cerr<<clock()<<endl;
}
}
namespace STAR
{
int rt;
int rnk(int x,int y){return x==y?1:x==rt||y==rt?2:3;}
void solve()
{
	for(int i=1;i<=n;i++)
		if(g[i].size()==n-1)rt=i;
	while(q--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		VI f1,f2;
		if(ox)
		{
			f1={s};
			if(s!=t)f1.PB(t);
			if(s!=rt&&t!=rt&&s!=t)f1.PB(rt);
		}
		else f1={s};
		if(oy)
		{
			f2={s};
			if(s!=t)f2.PB(t);
			if(s!=rt&&t!=rt&&s!=t)f2.PB(rt);
		}
		else f2={t};

		int ans=0;
		for(int i:f1) for(int j:f2)ans+=rnk(i,j)<=r;
		cout<<ans<<endl;
	}
}
}
namespace R1
{
const int L=17;
int dfn[N],dep[N],st[L][N],df;
void dfs(int x,int fa)
{
	dep[x]=dep[fa]+1,dfn[x]=++df;
	st[0][df]=dep[x];
	for(int y:g[x])
		if(y!=fa)dfs(y,x);
}
int mn(int l,int r)
{
	//cerr<<l<<" "<<r<<endl;
	int t=__lg(r-l+1);
	return min(st[t][l+(1<<t)-1],st[t][r]);
}
int lcad(int x,int y)
{
	if(x==y)return dep[x];
	x=dfn[x],y=dfn[y];
	if(x>y)swap(x,y);
	return mn(x+1,y)-1;
}
void solve()
{
	dfs(1,0);
	for(int i=1;i<L;i++)
		for(int j=1<<i;j<=n;j++)
			st[i][j]=min(st[i-1][j],st[i-1][j-(1<<i-1)]);
	while(q--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox&&oy)cout<<dep[s]+dep[t]-(lcad(s,t)<<1)+1<<endl;
		else cout<<(ox||oy||s==t)<<endl;
	}
}
}

int main()
{
#ifndef LOCAL
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
#endif
	ios::sync_with_stdio(0),cin.tie(0);

	int SUB;cin>>SUB>>n;
	for(int i=1,u,v;i<n;i++)cin>>u>>v,g[u].PB(v),g[v].PB(u);
	
	cin>>q;

	if(SUB>=5&&SUB<=8) BF::solve();
	if(SUB==1) STAR::solve();
	if(SUB==2) R1::solve();

	return 0;
}