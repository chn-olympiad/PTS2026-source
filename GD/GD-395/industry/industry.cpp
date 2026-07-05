#include<bits/stdc++.h>
#define int long long
#define N 2005
#define wk(x) write(x),putchar(' ')
#define wh(x) write(x),putchar('\n')
using namespace std;
int n,m,k,jk,ans,sum,num,cnt,tot;
int head[N],dis[N],vis[N],wis[N],f[N],F[N][N];
vector<int> g[N],G[N];

void read(int &x){
	x=0;int ff=1;char ch=getchar();
	while(!(ch>='0'&&ch<='9')) ff=(ch=='-'?-1:ff),ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
	x*=ff;return;
}

void write(int x){
	if(x<0){x=-x;putchar('-');}
	if(x>=10) write(x/10);
	putchar('0'+(x%10));return;
}

void dfs(int x,int y,int z){
	bool flg=0;
	for(auto v:g[x]){
		if(v==y) continue;
		dfs(v,x,z);flg=1;
		for(int j=0;j<(int)G[v].size();j++)
		G[x].push_back(G[v][j]);
	}
	if(!flg) F[z][x]=1,G[x].push_back(1);
	else{
		sort(G[x].begin(),G[x].end());int zz=1;
		for(int i=(int)G[x].size()-1;i>=0;i--) zz=zz*3+G[x][i];
		F[z][x]=zz;G[x].push_back(zz);
	}return;
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(jk);read(n);
	priority_queue<int> q;
	priority_queue<pair<int,int> > p;
	for(int i=1,x,y;i<n;i++) read(x),read(y),g[x].push_back(y),g[y].push_back(x);
	for(int i=1;i<=n;i++){
		dfs(i,0,i);tot=0;
		for(int j=1;j<=n;j++) p.push({F[i][j],j});//,wk(F[i][j]);
//		puts("");
		int z=-1;
		while(!p.empty()){
			pair<int,int> A=p.top();p.pop();
//			wh(F[i][A.second]);
			if(z!=F[i][A.second]) z=F[i][A.second],F[i][A.second]=++tot;
			else F[i][A.second]=tot;
			//wh(-q.top());
		}
//		for(int j=1;j<=n;j++) wk(F[i][j]);
//		puts("");
		for(int j=0;j<=n;j++) G[j].clear();
	}
	read(jk);while(jk--){
		int S,T,O1,O2,r;
		read(S),read(T),read(O1),read(O2),read(r);
		if(F[S][T]<=r) wh(1);
		else wh(0);
	}
	return 0;
}/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

*/
