#include <bits/stdc++.h>
using namespace std;
template<typename T>
void chkmx(T &x,const T y){if(x<y)x=y;}
template<typename T>
void chkmn(T &x,const T y){if(y<x)x=y;}
typedef long long ll;
#define pu push_back
#define rsz resize

const int N=1e5+5;
vector<int> a[N];
int fa[N],h[N],n;

int rk[N];
vector<int> nd[N];
int cmp(int x,int y){
	if(h[x]!=h[y]) return h[x]-h[y];
	if(h[x]==1) return 0;
	int lim=min(a[x].size(),a[y].size())-1;
	for(int i=1;i<=lim;i++){
		if(rk[a[x][i]]!=rk[a[y][i]])
			return rk[a[x][i]]-rk[a[y][i]];
	}
	if(a[x].size()==a[y].size()) return 0;
	return (int)a[x].size()-(int)a[y].size();
}
bool tr_greater(int x,int y){
	return cmp(x,y)>0;
}

void Dfs(int x,int lst){
	fa[x]=lst; h[x]=1;
	for(auto i:a[x]) if(i!=lst){
		Dfs(i,x);chkmx(h[x],h[i]+1);
	}
	nd[h[x]].pu(x);
}
int Solve(int x,int y){
	for(int i=0;i<=n;i++) nd[i].clear();
	h[0]=0; Dfs(x,0);
	for(int i=1;i<=n;i++){
		if(!nd[i].size()) continue;
		if(nd[i][0]==x) continue;//跳过root
		
		// if(i==2){for(auto j:nd[i]) printf("%d ",j);printf("\n");}

		for(auto j:nd[i]) sort(a[j].begin(),a[j].end(),tr_greater);
		sort(nd[i].begin(),nd[i].end(),tr_greater);
		rk[nd[i][0]]=-1;
		for(int j=1;j<nd[i].size();j++){
			rk[nd[i][j]] = rk[nd[i][j-1]];
			if(cmp(nd[i][j],nd[i][j-1])!=0) rk[nd[i][j]]--;
		}
	}
	// for(int i=1;i<=n;i++){//cerr<<i<<"\n";
	// 	assert(i==x||a[i][0]==fa[i]);
	// }
	if(y==x) return 1;
	int ret=2;
	for(int i=1;i<=n;i++){
		if(i==x||i==y) continue;
		if(h[i]>h[y]) ret++;
		if(h[i]==h[y]&&rk[i]>rk[y]) ret++;
	}
	return ret;
}
void work3(){
	int Q;
	scanf("%d",&Q);
	for(int i=1;i<=Q;i++){
		int x,y,o_x,o_y,rk,cp;
		scanf("%d%d%d%d%d",&x,&y,&o_x,&o_y,&rk);
		printf("%d\n",((cp=Solve(x,y))<=rk));
		// cerr<<cp<<"\n";
	}
}


int c1_mid;
vector<int> c1_x,c1_y;
int c1_solve(int x,int y){
	if(x==c1_mid) return y==x?1:2;

	if(y==c1_mid) return 2;
	return y==x?1:3;
}
void work1(){
	for(int i=1;i<=n;i++) if(a[i].size()==n-1) c1_mid=i;
	int Q;scanf("%d",&Q);

	for(int i=1;i<=Q;i++){
		int x,y,o_x,o_y,rk;
		scanf("%d%d%d%d%d",&x,&y,&o_x,&o_y,&rk);
		c1_x.clear();c1_y.clear();

		c1_x.pu(x);
		if(o_x){
			if(x!=y) c1_x.pu(y);
			if(x!=c1_mid&&y!=c1_mid) c1_x.pu(c1_mid);
		}

		c1_y.pu(y);
		if(o_y){
			if(x!=y) c1_y.pu(x);
			if(x!=c1_mid&&y!=c1_mid) c1_y.pu(c1_mid);
		}

		int ret=0;
		for(auto ix:c1_x) for(auto iy:c1_y){
			if(c1_solve(ix,iy)<=rk) ++ret;
		}
		printf("%d\n",ret);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int Tid;
	scanf("%d",&Tid);
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		a[u].pu(v);
		a[v].pu(u);
	}

	if(Tid==1) work1();
	// if(Tid==2) work2();
	if(Tid>=3) work3();
	return 0;
}

/*
3

10
1 2
1 6
2 3
3 4
3 5
6 7
6 9
7 8
9 10

1
2 3 0 0 1

10
2 1 0 0 1
2 2 0 0 1
2 3 0 0 1
2 4 0 0 1
2 5 0 0 1
2 6 0 0 1
2 7 0 0 1
2 8 0 0 1
2 9 0 0 1
2 10 0 0 1

*/