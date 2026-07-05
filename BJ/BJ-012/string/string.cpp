#include<stdio.h>
#include<queue>
#include<unordered_map>
using namespace std;
typedef unsigned long long ULL;
const int NR=2e2+5;
const int MR=3e3+5;
const ULL P=192484291;
char s[NR];
struct Node
{
	int al,mn,p;
	bool fl;
};
ULL gethas(Node &x)
{
	return (x.fl+10)*P+(x.mn+10)*P*P+(x.p+10)*P*P*P+(x.al+10)*P*P*P*P;
}
unordered_map<ULL,int> dis;
unordered_map<ULL,pair<Node,bool> > lst;
int bord[NR];
int n;
int getnxt(int x,int c)
{
	if(x==n) x=bord[x];
	if(s[x+1]==c+'0') return x+1;
	return x?getnxt(bord[x],c):0;
}
int f[NR][2],g[NR][2],nxt[NR][2];
ULL hst;
void print(Node x)
{
	//printf("%d\n",x.al);
	vector<int> ve;
	while(1)
	{
		ULL h=gethas(x);
		if(h==hst) break;
		pair<Node,bool> r=lst[h];
		ve.push_back((int)r.second);
		x=r.first;
	}
	for(int i=(int)ve.size()-1;i>=0;--i) printf("%d",ve[i]);
	puts("");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int CC,T;scanf("%d%d",&CC,&T);
	while(T--)
	{
		dis.clear(),lst.clear();
		int K;scanf("%d%d",&n,&K);
		scanf("%s",s+1);
		queue<Node> q;
		Node st=(Node){0,0,0,0};
		hst=gethas(st);
		q.push((Node){0,0,0,0});
		dis[hst]=0;
		bool ans=0;
		for(int i=2;i<=n;++i) bord[i]=getnxt(bord[i-1],s[i]-'0');
		for(int i=0;i<=n;++i)
		{
			nxt[i][0]=getnxt(i,0);
			nxt[i][1]=getnxt(i,1);
			int x=i;
			f[i][0]=f[i][1]=0;
			g[i][0]=g[i][1]=0;
			if(x==n) x=bord[x];
			while(1)
			{
				if(s[x+1]=='0')
				{
					f[i][0]+=(x!=n-1);
				}
				else
				{
					f[i][0]+=1;
					g[i][0]+=1;
					f[i][1]+=(x!=n-1);
				}
				if(x==0) break;
				x=bord[x];
			}
		}
		while(!q.empty())
		{
		
			Node x=q.front();q.pop();
			int d=dis[gethas(x)];
			//printf("%d %d %d %d\n",x.al,x.mn,x.p,x.fl);
			Node y;
			{
				y.al=x.al+x.mn+f[x.p][0];
				y.mn=x.mn+g[x.p][0];
				y.p=nxt[x.p][0];
				y.fl=x.fl;
				if(y.p==n) y.fl=1;
				ULL h=gethas(y);
				if(!dis.count(h)&&y.al<=K)
				{
					dis[h]=d+1;
					q.push(y);
					lst[h]=make_pair(x,0);
				}
				if(y.fl&&y.al==K)
				{
					print(y);
					ans=1;
					break;
				}
			}
			{
				y.al=x.al+x.mn+f[x.p][1];
				y.mn=x.mn+g[x.p][1];
				y.p=nxt[x.p][1];
				y.fl=x.fl;
				if(y.p==n) y.fl=1;
				ULL h=gethas(y);
				if(!dis.count(h)&&y.al<=K)
				{
					dis[h]=d+1;
					lst[h]=make_pair(x,1);
					q.push(y);
				}
				if(y.fl&&y.al==K)
				{
					print(y);
					ans=1;
					break;
				}
			}
		}
		if(!ans) puts("Impossible");
	}
	return 0;
}