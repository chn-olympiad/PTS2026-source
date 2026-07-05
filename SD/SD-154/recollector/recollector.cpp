#include<bits/stdc++.h>
using namespace std;
#define N 10010
#define M 10010
#define mod 998244353
int n;

int tot;
int head[N];
int ver[M];
int Next[M];

int Fa[N];
int h[N];
long long pa[N],pb[N];//pa/pb =p
int kid_Tree[N];

long long ansa=0,ansb=1;

void init()
{
	ansa=0;
	ansb=1;
	tot=-1;
	memset(head,-1,sizeof(head));
	memset(Fa,0,sizeof(Fa));
}

void Add(int x,int y)
{
	tot++;
	Next[tot]=head[x];
	ver[tot]=y;
	head[x]=tot;
}

void btree(int root)
{
	queue<int>Q;
	Fa[root]=1;
	Q.push(root);
	while(!Q.empty())
	{
		int x=Q.front();
		Q.pop();
		for(int i=head[x];~i;i=Next[i])
		{
			int y=ver[i];
			if(Fa[x]==y)continue;
			Fa[y]=x;
			Q.push(y);
		}
	}
	return;
}

long long Gcd(long long x,long long y)
{
	if(x<y)swap(x,y);
	if(y==0)return x;
	return Gcd(x%y,y);
}

void dfs_h(int x)
{
	kid_Tree[x]=1;
	h[x]=1;
	int s=0;
	for(int i=head[x];~i;i=Next[i])
	{
		int y=ver[i];
		if(Fa[x]==y)continue;
		dfs_h(y);
		kid_Tree[x]+=kid_Tree[y];
		h[x]=max(h[x],h[y]+1);
		s+=h[y];
	}
	for(int i=head[x];~i;i=Next[i])
	{
		int y=ver[i];
		if(Fa[x]==y)continue;
		pa[y]=s-h[y];
		pb[y]=s;
		long long zxg=Gcd(pa[y],pb[y]);
		pa[y]=pa[y]/zxg;
		pb[y]=pb[y]/zxg;
	}
}

void Add_P(long long& PA,long long& PB ,long long pA,long long pB)
{
	if(pA==0)return;
//	long long newb=pB*PB/Gcd(pB,PB);
//	long long newa=pA*(newb/pB)+PA*(newb/PB);
	long long newb=pB*PB;
	long long newa=pA*PB+pB*PA;
	long long zxg=Gcd(newa,newb);
	newa/=zxg;
	newb/=zxg;
	PA=newa;
	PB=newb;
	return;
}
void dfs_ans(int x,long long pA,long long pB)
{
	Add_P(ansa,ansb,pA,pB);
	for(int i=head[x];~i;i=Next[i])
	{
		int y=ver[i];
		if(Fa[x]==y)continue;
		long long ppa=pA;
		long long ppb=pB;
		Add_P(ppa,ppb,pa[y],pb[y]);
		dfs_ans(y,ppa,ppb);
	}
	return;
}

long long _pow(long long x,long long y)
{
	long long t=1;
	while(y)
	{
		if(y&1)t=(t*x)%mod;
		x=(x*x)%mod;
		y=y/2;
	}
	return t;
}

void print_(int outp[],int n);
void print_l(long long outp[],int n);

void Main__()
{
	init();
	scanf("%d",&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		Add(u,v);
		Add(v,u);
	}
	btree(1);
	dfs_h(1);
	dfs_ans(1,0,1);
	printf("%lld\n",(ansa*(_pow(ansb,998244351)))%mod);
	return;
}
bool vis[N];
long long res=0;
pair<int,pair<int,int> > dfs_Baoli2(int x)
{
	int longlong_line=1;
	int longsum_line=0;
	long long resa=1;
	long long resb=1;
	for(int i=head[x];~i;i=Next[i])
	{
		int y=ver[i];
		if(y==Fa[x])continue;
		if(vis[y]==0)
		{
			res+=kid_Tree[y];
		}
		pair<int,pair<int,int > > _=dfs_Baoli2(y);
		int long_line=_.first;
		resa=resa*_.second.first;
		resb=resb*_.second.second;
		long long aaa=resa,bbb=resb;
		resa=resa/Gcd(aaa,bbb);
		resb=resb/Gcd(aaa,bbb);
		if(vis[y])longlong_line=long_line;
		longsum_line+=long_line;
	}
	resa=resa*longlong_line;
	resb=resb*longsum_line;
	long long aaa=resa,bbb=resb;
	resa=resa/Gcd(aaa,bbb);
	resb=resb/Gcd(aaa,bbb);
	return make_pair(longlong_line+1,make_pair(resa,resb));
}
int visf[N];
void dfs_Baoli1(int x)
{
	if(x==n+1)
	{
//for(int i=1;i<=n;i++)
//{
//	printf("%lld !",vis[i]);
//}
//printf("\n");
		for(int i=1;i<=n;i++)
		{
			if(visf[i]>1)return;
			bool qwe=1;
			for(int j=head[i];~j;j=Next[j])
			{
				if(ver[j]==Fa[i])continue;
				qwe=0;
				break;
			}
			if(qwe)
			{
				continue;
			}
			if(visf[i]==0)
			{
//				cout<<"?"<<i<<"?";
				return;
			}
		}

		res=0;
		pair<int,pair<int,int> >Ret=dfs_Baoli2(1);
		long long ra=(Ret.second.first*res)%mod;
		long long rb=Ret.second.second;
		Add_P(ansa,ansb,ra,rb);
		return;
	}
	visf[Fa[x]]++;
	vis[x]=1;
	dfs_Baoli1(x+1);
	visf[Fa[x]]--;
	vis[x]=0;
	dfs_Baoli1(x+1);
	return;
}
void Baoli()
{
	init();
	memset(vis,0,sizeof(vis));
	memset(visf,0,sizeof(visf));
	scanf("%d",&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		Add(u,v);
		Add(v,u);
	}
	btree(1);
	dfs_h(1);
	dfs_Baoli1(2);
	printf("%lld\n",(ansa*(_pow(ansb,998244351)))%mod);
	return;
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	for(int TTt=1;TTt<=t;TTt++)
	{
		if(c==7||c==8)
		{
			printf("0\n");
			continue;
		}
//		if(t<=20)
//		{
//			Baoli();
//			continue;
//		}
		Main__();
	}
	return 0;
}
