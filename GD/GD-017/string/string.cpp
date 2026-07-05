#include <iostream>
#include <algorithm> 
#include <cstdio>
#include <vector>
#include <cstring>

using namespace std;

namespace Exber
{

const int KS=3005,B=80,S=205;
const int inf=1e8;

int n,m;
char a[S];
int fail[S],to[S][2],adj[S][2],adk[S][2];
int add[S];
bool vis[KS*B*S*2];
int lst[KS*B*S*2],val[KS*B*S*2];
int hed,til,que[KS*B*S*2];
char res[KS*2];

inline int getid(int k,int j,int i,int x)
{
	return k*B*S*2+j*S*2+i*2+x;
}

inline void decid(int id,int &k,int &j,int &i,int &x)
{
	x=id%2,id/=2;
	i=id%S,id/=S;
	j=id%B,id/=B;
	k=id;
}

inline void slove()
{
	cin>>n>>m;
	cin>>a;
	for(int i=n;i>=1;i--) a[i]=a[i-1]-'0';
	fail[1]=0; 
	for(int i=2,j=0;i<=n;i++)
	{
		while(j!=0&&a[j+1]!=a[i]) j=fail[j];
		if(a[j+1]==a[i]) j++;
		fail[i]=j;
	}
	to[0][0]=to[0][1]=0;
	for(int i=0;i<=n;i++)
		for(int x:{0,1})
		{
			if(i<n&&a[i+1]==x) to[i][x]=i+1,adj[i][x]=adk[i][x]=0;
			else
			{
				to[i][x]=to[fail[i]][x];
				adj[i][x]=adk[i][x]=0;
				for(int j=1;j<=i+1-to[fail[i]][x];j++)
				{
					int l=0;
					while(l<i-j+1&&l<n-1&&a[j+l]==a[1+l]) l++;
					int nxt=(j+l==i+1?x:a[j+l]);
					if(nxt<a[1+l]) adk[i][x]+=i+1-j+1,adj[i][x]++;
					else adk[i][x]+=l;
				}
			}
		}
	add[0]=0;
	for(int i=1;i<=n;i++)
	{
		add[i]=0;
		for(int j=1;j<=i;j++)
		{
			int l=0;
			while(l<i-j+1&&l<n-1&&a[j+l]==a[1+l]) l++;
			int nxt=(j+l==i+1?1:a[j+l]);
			if(nxt<a[1+l]) add[i]+=i-j+1;
			else add[i]+=l;
		}
	}
	memset(vis,0,sizeof(vis));
	vis[getid(0,0,0,0)]=true,lst[getid(0,0,0,0)]=-1;
	hed=1,til=0;
	que[++til]=getid(0,0,0,0);
	int ans=-1;
	while(hed<=til)
	{
		int u=que[hed++];
		int k,j,i,x;
		decid(u,k,j,i,x);
		if(x&&k+add[i]==m)
		{
			ans=u;
			break;
		}
		for(int w:{0,1})
		{
			int nk=k+j+adk[i][w];
			int nj=j+adj[i][w];
			int ni=to[i][w];
			int nx=(x||ni==n);
			if(nk>m) continue;
			int v=getid(nk,nj,ni,nx);
			if(!vis[v])
			{
				vis[v]=true;
				lst[v]=u,val[v]=w;
				que[++til]=v;
			}
		}
	}
	if(ans==-1) cout<<"Impossible\n";
	else
	{
		int len=0;
		while(ans!=0) res[len++]=val[ans]+'0',ans=lst[ans];
		reverse(res,res+len);
		res[len]=0;
		cout<<res<<'\n';
	}
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	int c,T;
	cin>>c>>T;
	while(T-->0) slove();
	return 0;
}

}

int main(){return Exber::main();}
