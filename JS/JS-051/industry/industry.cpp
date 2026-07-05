#include <bits/stdc++.h>
using namespace std;
const int siz=1e5+10;
vector<int> v[siz],dd[siz];
vector<int> so[siz];
int dep[siz],ans[siz],fa[siz],rk[siz],kr[siz],tw[siz];
void dfs(int x,int pr)
{
//	cerr<<x<<' '<<pr<<'\n';
	so[x].clear(),dep[x]=1;
	for(int y:v[x])
		if(y!=pr)dfs(y,x),dep[x]=max(dep[x],dep[y]+1),so[x].push_back(y);
	dd[dep[x]].push_back(x);
}
void nen(int x,int pr)
{
//	cerr<<x<<' '<<pr<<'\n';
	fa[x]=pr,dep[x]=dep[pr]+1;
	for(int y:v[x])
		if(y!=pr)nen(y,x);
}
bool eq(int x,int y)
{
	if(so[x].size()!=so[y].size())return 0;
	for(int i=0;i<so[x].size();i++)
		if(rk[so[x][i]]!=rk[so[y][i]])return 0;
	return 1;
}
bool cmq(int x,int y){return rk[x]>rk[y];}
bool cmp(int x,int y)
{
	if(rk[x]!=-1&&rk[y]!=-1)return rk[x]<rk[y];
	int len=min(so[x].size(),so[y].size());
	for(int i=0;i<len;i++)
		if(rk[so[x][i]]<rk[so[y][i]])return 1;
		else if(rk[so[x][i]]>rk[so[y][i]])return 0;
	return (so[x].size()<so[y].size());
}
struct qu{int b,c,id;};
vector<qu> q[siz];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,t;
	cin>>c;
	int n,m;
	cin>>n;
	for(int i=1,x,y;i<n;i++)
		cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
	cin>>m;
	if(c>=5&&c<=8)
	{
		for(int i=1,a,b,c,d,e;i<=m;i++)
			cin>>a>>b>>c>>d>>e,q[a].push_back({b,e,i});
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n;j++)
				rk[j]=-1,kr[j]=tw[j]=0,dd[j].clear(),so[j].clear();
			dfs(i,0);
			int cnt=0,now=0;
			for(int j=1;j<=dep[i];j++)
			{
				for(int z:dd[j])sort(so[z].begin(),so[z].end(),cmq);
				sort(dd[j].begin(),dd[j].end(),cmp);
			//	if(j==3)cerr<<cmp(7,17)<<'\n';
			//	cerr<<j<<'\n';
				for(int k=0;k<dd[j].size();k++)
				{
					cnt++;
					
					if(!(k&&eq(dd[j][k],dd[j][k-1])))now=cnt;
				//	cerr<<k<<' '<<now<<' '<<cnt<<' '<<dd[j][k]<<'\n';
					rk[dd[j][k]]=now;
				}
			}
		//	cerr<<"shushu\n";
			for(int j=1;j<=n;j++)kr[rk[j]]++;
			cnt=1;
			for(int j=n;j>=1;j--)if(kr[j])
				tw[j]=cnt,cnt+=kr[j];
		//	for(int j=1;j<=n;j++)
		//		cout<<rk[j]<<' ';
		//	cout<<'\n';
			for(qu o:q[i])
				ans[o.id]=(tw[rk[o.b]]<=o.c);
		}
		for(int i=1;i<=m;i++)
			cout<<ans[i]<<'\n';
	}
	else if(c==1)
	{
		int cf=0;
		for(int i=1;i<=n;i++)
			if(v[i].size()!=1)cf=i;
		while(m--)
		{
			int a,b,c,d,e;
			cin>>a>>b>>c>>d>>e;
			if(a==b)cout<<"1\n";
			else if(a==cf||b==cf)
			{
				if(!c&&!d)cout<<(e>=2)<<'\n';
				else if(c+d==1)cout<<1+(e>=2)<<'\n';
				else cout<<2+2*(e>=2)<<'\n';
			}
			else
			{
				if(!c&&!d)cout<<(e>=3)<<'\n';
				else if(c+d==1)cout<<(1+(e>=2)+(e>=3))<<'\n';
				else cout<<(3+4*(e>=2)+2*(e>=3))<<'\n';
			}
		}
	}
	else if(c==2)
	{
		nen(1,0);
		while(m--)
		{
			int a,b,c,d,e;
			cin>>a>>b>>c>>d>>e;
			if(!c&&!d)cout<<(a==b)<<'\n';
			else if(c&&d)
			{
				int fx=a,fy=b;
				if(dep[a]<dep[b])swap(a,b);
				while(dep[a]>dep[b])a=fa[a];
				while(a!=b)a=fa[a],b=fa[b];
				cout<<dep[fx]+dep[fy]-dep[a]-dep[fa[a]]<<'\n';
			}
			else
			{
				int fx=a,fy=b,lc=(c?a:b),ans=0;
				if(dep[a]<dep[b])swap(a,b);
				while(dep[a]>dep[b])ans|=(lc==a),a=fa[a];
				while(a!=b)ans|=(lc==a||lc==b),a=fa[a],b=fa[b];
				ans|=(lc==a);
				cout<<ans<<'\n';
			}
		}
	}
	return 0;
}
/*
shushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushu
shushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushushu
shushushushushushushushushushushushushushushushushushu
*/