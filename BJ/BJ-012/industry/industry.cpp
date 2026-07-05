#include<stdio.h>
#include<vector>
#include<algorithm>
using namespace std;
typedef unsigned long long ULL;
const int NR=1e5+5;
const int MR=2e5+5;
const ULL P=192484291;
ULL calc(ULL x)
{
	x^=P;
	x^=(x<<3);
	x^=(x>>7);
	x^=(x<<15);
	x^=(x>>8);
	return x;
}
namespace sol1
{
	int u[NR],v[NR];
	void solve()
	{
		int n;scanf("%d",&n);
		for(int i=1;i<n;++i) scanf("%d%d",u+i,v+i);
		int rt=1;
		if(n>2)
		{
			if(u[1]==u[2]||u[1]==v[2]) rt=u[1];
			else rt=v[1];
		}
		int Q;scanf("%d",&Q);
		while(Q--)
		{
			int s,t,ox,oy,r;scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			vector<int> X;
			int ans=0;
			if(!ox) X.push_back(s);
			else
			{
				if(s==t) X.push_back(s);
				else if(s==rt||t==rt) X.push_back(s),X.push_back(t);
				else X.push_back(s),X.push_back(t),X.push_back(rt);
			}
			vector<int> Y;
			if(!oy) Y.push_back(t);
			else
			{
				if(s==t) Y.push_back(s);
				else if(s==rt||t==rt) Y.push_back(s),Y.push_back(t);
				else Y.push_back(s),Y.push_back(t),Y.push_back(rt);
			}
			for(int i=0;i<X.size();++i)
			{
				for(int j=0;j<Y.size();++j)
				{
					if(X[i]==rt)
					{
						int c=(Y[j]!=rt)+1;
						ans+=(c<=r);
					}
					else
					{
						int c=3;
						if(Y[j]==X[i]) c=1;
						else if(Y[j]==rt) c=2;
						ans+=(c<=r);
					}
				}
			}
			printf("%d\n",ans);
		}
	}
}
namespace sol2
{
	struct Edge
	{
		int v,nxt;
	}g[NR<<1];
	int fte[NR],gsz;
	void adde(int u,int v)
	{
		g[++gsz]=(Edge){v,fte[u]};
		fte[u]=gsz;
	}
	int fa[NR];
	int dep[NR];
	void dfs(int x,int fath)
	{
		fa[x]=fath;
		dep[x]=dep[fath]+1;
		for(int i=fte[x];i;i=g[i].nxt)
		{
			int y=g[i].v;
			if(y==fath) continue;
			dfs(y,x);
		}
	}
	void solve()
	{
		int n;scanf("%d",&n);
		for(int i=1;i<n;++i)
		{
			int u,v;scanf("%d%d",&u,&v);
			adde(u,v);
			adde(v,u);
		}
		dfs(1,0);
		int Q;scanf("%d",&Q);
		while(Q--)
		{
			int s,t,ox,oy,r;scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(!ox&&!oy) {printf("%d\n",(s==t));continue;}
			if(!ox||!oy) {puts("1");continue;}
			int ans=0;
			while(dep[s]>dep[t]) s=fa[s],++ans;
			while(dep[s]<dep[t]) t=fa[t],++ans;
			while(s!=t) s=fa[s],t=fa[t],ans+=2;
			++ans;
			printf("%d\n",ans);
		}
	}
	
}

const int KR=4e3+5;
namespace sol3
{
	struct Edge
	{
		int v,nxt;
	}g[NR<<1];
	int fte[NR],gsz;
	int U[NR<<1],V[NR<<1];
	void adde(int u,int v)
	{
		g[++gsz]=(Edge){v,fte[u]};
		fte[u]=gsz;
		U[gsz]=u,V[gsz]=v;
	}
	
	ULL has[NR<<1];
	ULL gethas(int id)
	{
		if(has[id]) return has[id];
		int x=U[id],y=V[id];
		for(int i=fte[y];i;i=g[i].nxt)
		{
			has[id]+=calc(gethas(i));
		}
		return has[id];
	}
	short fl[KR][KR];
	int in[NR];
	short getf(int a,int b)
	{
		//printf("%d %d\n",a,b);
		if(fl[a][b]!=19248) return fl[a][b];
		if(fl[b][a]!=19248) return fl[a][b]=-fl[b][a];
		if(in[V[a]]==1&&in[V[b]]==1) return fl[a][b]=0;
		if(in[V[a]]==1) return fl[a][b]=-1;
		if(in[V[b]]==1) return fl[a][b]=1;
		vector<int> vea,veb;
		for(int i=fte[V[a]];i;i=g[i].nxt)
		{
			if(g[i].v!=U[a]) vea.push_back(i);
		}
		for(int i=fte[V[b]];i;i=g[i].nxt)
		{
			if(g[i].v!=U[b]) veb.push_back(i);
		}
		for(int i=0;i<vea.size();++i)
			for(int j=i+1;j<vea.size();++j)
			{
				if(getf(vea[i],vea[j])==-1) swap(vea[i],vea[j]);
			}
		for(int i=0;i<veb.size();++i)
			for(int j=i+1;j<veb.size();++j)
			{
				if(getf(veb[i],veb[j])==-1) swap(veb[i],veb[j]);
			}
		for(int i=0;i<vea.size()&&i<veb.size();++i)
		{
			short ret=getf(vea[i],veb[i]);
			if(ret) return fl[a][b]=ret;
		}
		if(vea.size()!=veb.size()) return fl[a][b]=(vea.size()>veb.size())?1:-1;
		//if(U[a]==3&&V[a]==1&&U[b]==3&&V[b]==4) printf("%d %d %d\n",a,b,fl[a][b]);
		return fl[a][b]=0;
	}
	int kth[KR][KR];
	int num;
	int tmp[NR];
	
	void dfs(int x,int fa)
	{
		for(int i=fte[x];i;i=g[i].nxt)
		{
			int y=g[i].v;
			if(y==fa) continue;
			tmp[++num]=i;
			dfs(y,x);
		}
	}
	bool cmp(int x,int y)
	{
		return fl[x][y]?(fl[x][y]==1):(x>y);
	}
	void solve()
	{
		int n;scanf("%d",&n);
		for(int i=1;i<n;++i)
		{
			int u,v;scanf("%d%d",&u,&v);
			adde(u,v);
			adde(v,u);
			++in[u],++in[v];
		}
		//for(int i=1;i<=gsz;++i) if(!has[i]) gethas(i);
		for(int i=1;i<=gsz;++i) for(int j=1;j<=gsz;++j) fl[i][j]=19248;
		for(int i=1;i<=gsz;++i) fl[i][i]=0;
		for(int i=1;i<=gsz;++i)
		{
			for(int j=1;j<=gsz;++j)
			{
				if(fl[i][j]==19248) getf(i,j);
			}
		}
		for(int i=1;i<=n;++i)
		{
			num=0;
			dfs(i,0);
			sort(tmp+1,tmp+n,cmp);
			/*
			if(i==3)
			{
				for(int j=1;j<n;++j) printf("%d ",tmp[j]);
				puts("");
				printf("%d\n",fl[5][8]);
			}
			*/
			kth[i][i]=1;
			int lst=1;
			for(int j=1;j<n;++j)
			{
				if(j==1||fl[tmp[j-1]][tmp[j]]) kth[i][V[tmp[j]]]=j+1,lst=j+1;
				else kth[i][V[tmp[j]]]=lst;
			}
			/*
			if(i==1633)
			{
				printf("%d %d %d %d\n",U[tmp[1]],V[tmp[1]],U[tmp[2]],V[tmp[2]]);
				printf("%d\n",kth[1633][989]);
				//for(int i=1;i<n;++i) if(V[tmp[i]]==989) printf("%d\n",tmp[i]);
				int ct=0;
				for(int i=1;i<n;++i) if(fl[tmp[i]][2074]==1) ++ct;
				for(int i=1;i<n;++i) if(tmp[i]==2074) printf("%d\n",i);
				printf("%d\n",ct);
				for(int j=1;j<=192;++j) printf("%d ",fl[tmp[j]][tmp[j+1]]);
				puts("");
				for(int j=1;j<=n;++j) printf("%d ",kth[i][j]);
				puts("");
			}
			*/
		}
		int Q;scanf("%d",&Q);
		while(Q--)
		{
			int s,t,ox,oy,r;scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			printf("%d\n",kth[s][t]<=r);
		}
	}
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int CC;scanf("%d",&CC);
	if(CC==1)
	{
		sol1::solve();
		return 0;
	}
	if(CC==2)
	{
		sol2::solve();
		return 0;
	}
	if(CC<=8&&CC>=5)
	{
		sol3::solve();
		return 0;
	}
	return 0;
}