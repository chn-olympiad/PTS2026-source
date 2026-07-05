#include<cstdio>
#include<vector>
#include<unordered_map>
#include<algorithm>
using namespace std;
constexpr int N=1e5,INF=0x3f3f3f3f;
vector<int>e[N+5];
unordered_map<int,int>id[N+5];
struct tree
{
	int p,fa,rk;
};
tree tr[N*3+5];
int sm[N*3+5],cnt[N*3+5],st[N*3+5],head;
bool operator <(tree x,tree y)
{
	vector<int>ex=e[x.p],ey=e[y.p];
	sort(ex.begin(),ex.end(),[=](int a,int b){
		return tr[sm[id[a][x.p]]].rk>tr[sm[id[b][x.p]]].rk;
	});
	sort(ey.begin(),ey.end(),[=](int a,int b){
		return tr[sm[id[a][y.p]]].rk>tr[sm[id[b][y.p]]].rk;
	});
	for(int i=0,j=0;;i++,j++)
	{
		int rkx=0,rky=0;
		if(i<(int)ex.size()&&ex[i]==x.fa)
			i++;
		if(i<(int)ex.size())
			rkx=tr[sm[id[ex[i]][x.p]]].rk;
		if(j<(int)ey.size()&&ey[j]==y.fa)
			j++;
		if(j<(int)ey.size())
			rky=tr[sm[id[ey[j]][y.p]]].rk;
		if(rkx==0&&rky==0)
			return 0;
		else if(rkx!=rky)
			return rkx<rky;
	}
}
void ins(int p,int fa)
{
	for(int to:e[p])
	{
		if(to==fa)
			continue;
		if(tr[sm[id[to][p]]].rk==0)
			ins(to,p);
	}
	int l=0,r=head+1;
	while(l+1<r)
	{
		int mid=(l+r)>>1;
		if(tr[st[mid]]<tr[id[p][fa]])
			l=mid;
		else
			r=mid;
	}
	if(r>head||tr[id[p][fa]]<tr[st[r]])
	{
		for(int i=head;i>=r;i--)
		{
			st[i+1]=st[i];
			tr[st[i]].rk++;
		}
		st[r]=id[p][fa];
		tr[id[p][fa]].rk=r;
		head++;
	}
	sm[id[p][fa]]=st[r];
	cnt[st[r]]++;
}
int query_rk(int p,int fa,int ed)
{
	if(p==ed)
		return tr[sm[id[p][fa]]].rk;
	for(int to:e[p])
	{
		if(to==fa)
			continue;
		int t=query_rk(to,p,ed);
		if(t!=0)
			return t;
	}
	return 0;
}
int query_cnt(int p,int fa,int rk)
{
	int sum=(tr[sm[id[p][fa]]].rk>rk);
	for(int to:e[p])
	{
		if(to==fa)
			continue;
		sum+=query_cnt(to,p,rk);
	}
	return sum;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n,m,tot=0;
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
		tr[++tot]={u,v,0};
		id[u][v]=tot;
		tr[++tot]={v,u,0};
		id[v][u]=tot;
	}
	for(int i=1;i<=n;i++)
	{
		tr[++tot]={i,i,0};
		id[i][i]=tot;
		ins(i,i);
	}
	scanf("%d",&m);
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(query_cnt(s,s,query_rk(s,s,t))+1<=r)
			printf("1\n");
		else
			printf("0\n");
	}
	return 0;
}
