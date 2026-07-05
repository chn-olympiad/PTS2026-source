#include<bits/stdc++.h>
#define int long long
#define mp(a,b) make_pair(a,b) 
using namespace std;

inline int read(){
	int a=0,b=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-')	b=-1;
		c=getchar();
	}
	while(isdigit(c)){
		a=(a<<1)+(a<<3)+(c-'0');
		c=getchar();
	}
	return a*b;
} 
inline void write(int x){
	if(x<0)	putchar('-'),x=-x;
	if(x>=10)	write(x/10);
	putchar(x%10+48);
}
inline void write1(int x){
	write(x),putchar(' ');
}
inline void write2(int x){
	write(x),putchar('\n');
}
const int N=114514;
int n;
vector<int> g[N];
int fa[N][22],deg[N],dep[N];
void dfs(int u){
//	cout<<'#'<<u<<endl;
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(fa[u][0]==v)	continue;
		fa[v][0]=u;
		for(int j=1;j<=20;j++)	fa[v][j]=fa[fa[v][j-1]][j-1];
		dfs(v);
	}
}
int lca(int u,int v){
	if(dep[u]<dep[v])	swap(u,v);
	for(int i=20;i>=0;i--){
		if(dep[fa[u][i]]>=dep[v])	u=fa[u][i];
	}
	if(u==v)	return u;
	for(int i=20;i>=0;i--){
		if(fa[u][i]!=fa[v][i])	u=fa[u][i],v=fa[v][i];
	}
	return fa[u][0];
}

int id1=0;	//代表 id=1 时的 LCA  
int cal_id1(int s,int t,int r){
	if(s==t){
		if(r==n)	return 1;
		else	return 0;
	}
	else if(s!=id1&&t==id1){
		if(r>=n-1)	return 1;
		else	return 0;
	}
	else{
		return 1;
	}
}

#undef int
int main(){
	#define int long long
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int id=read();
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		g[u].push_back(v),g[v].push_back(u),deg[u]++,deg[v]++;
		if(deg[u]>=2)	id1=u; 
		if(deg[v]>=2)	id1=v;
	}
	dep[1]=1,dfs(1);
//	cout<<'^'<<id1<<endl;
	int q=read();
	while(q--){
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		int include13=0;
		if(id==1){
			if(ox==0&&oy==0){
//				cout<<'&'<<1<<' ';
				include13+=cal_id1(s,t,r);
			}
			if(ox==1&&oy==0){
//				cout<<'&'<<2<<' ';
				if(s==t){
					include13+=cal_id1(s,t,r);
				}
				else if(s==id1||t==id1){
					include13+=cal_id1(s,t,r);
					include13+=cal_id1(t,t,r);
				}
				else{
					include13+=cal_id1(s,t,r);
					include13+=cal_id1(t,t,r);
					include13+=cal_id1(id1,t,r);
				}
			}
			if(ox==0&&oy==1){
//				cout<<'&'<<3<<' ';
				if(s==t)	include13+=cal_id1(s,t,r);
				else if(s==id1||t==id1)	include13+=cal_id1(s,t,r),include13+=cal_id1(s,s,r);
				else include13+=cal_id1(s,t,r),include13+=cal_id1(s,id1,r),include13+=cal_id1(s,s,r); 
			}
			if(ox==1&&oy==1){
//				cout<<'&'<<4<<' ';
				if(s==t)	include13+=cal_id1(s,t,r);
				else{
					if(s==id1||t==id1){
						include13+=cal_id1(s,s,r),include13+=cal_id1(t,t,r);
						include13+=cal_id1(s,t,r),include13+=cal_id1(t,s,r);
					}
					else{
						include13+=cal_id1(s,s,r),include13+=cal_id1(t,t,r),include13+=cal_id1(s,id1,r);
						include13+=cal_id1(s,t,r),include13+=cal_id1(t,s,r),include13+=cal_id1(t,id1,r);
						include13+=cal_id1(id1,s,r),include13+=cal_id1(id1,t,r),include13+=cal_id1(id1,id1,r);
					}
				}
			}
			write2(include13);
		}
		else if(id==2){
			//答案是只有叶子是可以的？ 
			if(ox==0&&oy==0){
//				cout<<'#'<<1<<' ';
				if(deg[t]==1&&s!=t)	include13++;
			} 
			if(ox==0&&oy==1){
//				cout<<'#'<<2<<' ';
				if(deg[t]==1&&s!=t)	include13++;
			}
			if(ox==1&&oy==0){
//				cout<<'#'<<3<<' ';
				if(deg[s]==1&&s!=t)	include13++;
			}
			if(ox==1&&oy==1){
//				cout<<'#'<<4<<' ';
				int LCA=lca(s,t);
				int ver=dep[s]+dep[t]-dep[LCA]-dep[fa[LCA][0]];
				if(deg[s]==1)	include13+=ver-1;
				if(deg[t]==1)	include13+=ver-1;
			}
//			if(include13>0)	write1(include13);
//			putchar('\n');
			write2(include13);
		}
	}
	putchar('\n');
	return 0;
}//联合省选 2026 rp++  