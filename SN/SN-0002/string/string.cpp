//SN-0002 lishujia xiantieyizhongguojihezuoxuexiao
#include<bits/stdc++.h>
using namespace std;
const int N=205,M=3e3+5;
mt19937 rnd(time(0)^clock());
int C,T,n,k,tr[N][2],fail[N],sb[N],val[N],pp;
char s[N];
bitset<M>vis[2][N][M];
struct node{
	int op,x,num,cnt,dis;
};
struct node1{
	short a,b,c;
	bool op0,op1;
};
queue<node>q;
basic_string<node1>v[2][M];
void print(node w,int P)
{
	if(!w.dis)return;
	int x=0,op=0,pre=0;
	for(auto X:v[w.op][w.cnt])
		if(X.a==w.x&&X.b==w.num)
		{
			x=X.c,op=X.op0,pre=X.op1;
			break;
		}
	if(!pre)
	{
		int num=w.num-val[x],cnt=w.cnt-w.num-sb[w.x];
		print({op,x,num,cnt,w.dis-1},P);
		putchar('0');
	}
	else
	{
		int num=w.num,cnt=w.cnt-w.num-sb[w.x];
		print({op,x,num,cnt,w.dis-1},P);
		putchar('1');
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&C,&T);
	for(int P=1;P<=T;P++)
	{
		int flag=0;
		scanf("%d%d%s",&n,&k,s+1);
		if(s[1]=='0')tr[0][0]=1,tr[0][1]=0,val[0]=0;
		else tr[0][1]=1,tr[0][0]=0,val[0]=1;
		for(int i=0;i<=k;i++)v[0][i].clear(),v[1][i].clear();
		for(int i=1;i<n;i++)
		{
			val[i]=0,sb[i]=0;
			int x=i;			
			while(1)
			{
				if(!x)break;
				sb[i]++,x=fail[x];
			}
			x=i;
			while(1)
			{
				val[i]+=(s[x+1]=='1');
				if(!x)break;
				x=fail[x];
			}
			if(s[i+1]=='0')tr[i][0]=i+1,fail[i+1]=tr[fail[i]][0],tr[i][1]=tr[fail[i]][1];
			else tr[i][1]=i+1,fail[i+1]=tr[fail[i]][1],tr[i][0]=tr[fail[i]][0];
		}
		tr[n][0]=tr[fail[n]][0],tr[n][1]=tr[fail[n]][1],val[n]=sb[n]=0;
		int x=fail[n];
		while(1)
		{
			val[n]+=(s[x+1]=='1');
			if(!x)break;
			x=fail[x];
		}
		x=fail[n];
		while(1)
		{
			if(!x)break;
			sb[n]++;
			x=fail[x];
		}
		for(int i=0;i<=n;i++)for(int j=0;j<=k;j++)vis[0][i][j].reset(),vis[1][i][j].reset();
		while(q.size())q.pop();
		q.push({0,0,0,0,0}),vis[0][0][0][0]=1;
		while(q.size())
		{
			node w=q.front();
			q.pop();
			if(w.cnt==k&&w.op)
			{
				print(w,P),putchar('\n'),flag=1;
				break;
			}
			int op,x,num,cnt,dis;
			x=tr[w.x][0],op=(w.op|(x==n)),num=w.num+val[w.x],cnt=w.cnt+num+sb[x],dis=w.dis+1;
			if(cnt<=k&&!vis[op][x][num][cnt])q.push({op,x,num,cnt,dis}),vis[op][x][num][cnt]=1,v[op][cnt].push_back({x,num,w.x,(bool)w.op,false});
			x=tr[w.x][1],op=(w.op|(x==n)),num=w.num,cnt=w.cnt+num+sb[x],dis=w.dis+1;
			if(cnt<=k&&!vis[op][x][num][cnt])q.push({op,x,num,cnt,dis}),vis[op][x][num][cnt]=1,v[op][cnt].push_back({x,num,w.x,(bool)w.op,true});
		}
		if(!flag)printf("Impossible\n");
	}
	return 0;
}

