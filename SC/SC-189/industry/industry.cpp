#include<bits/stdc++.h>
using namespace std;
int const N=1e5+1;
vector<int> g[N];
int S[N],pre_1[N],pre[N];
int c,n,x,y,Q,s,t,ox,oy,mx,ans;
inline long long read(){
	char ch=getchar();
	long long res=0;
	int f=1;
	while(!isdigit(ch)){
		if(ch=='-'){
			f=-1;
		}
		ch=getchar();
	}
	while(isdigit(ch)){
		res=(res<<1)+(res<<3)+(ch^48);
		ch=getchar();
	}
	return res*f;
}
inline void print(long long x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9){
		print(x/10);
	}
	putchar((x%10)^48);
}
inline void dfs_1(int u,int fa){
	pre_1[u]=fa;
	for(int i=0;i<g[u].size();++i){
		int v=g[u][i];
		if(v==fa){
			continue;
		}
		dfs_1(v,u);
	}
}
inline void dfs(int u,int fa){
	S[u]=1;
	pre[u]=fa;
	for(int i=0;i<g[u].size();++i){
		int v=g[u][i];
		if(v==fa){
			continue;
		}
		dfs(v,u);
		S[u]+=S[v];
	}
}
inline int f(int x){
	int res=1;
	for(int i=1;i<=n;++i){
		res+=(S[x]<S[i]);
	}
	return res;
}
inline void solve(int &s,int &t,int &ox,int &oy,int &mx){
	ans=0;
	if(ox==0){
		memset(S,0,sizeof S);
		dfs(s,0);
		if(oy==0){
			ans+=(f(t)<=mx);
		}
		else if(oy==1){
			while(t!=pre[s]){
				ans+=(f(t)+1<=mx);
				t=pre[t];
			}
		}
	}
	else if(ox==1){
		dfs_1(s,0);
		int temp=s;
		while(temp!=pre_1[t]){
			memset(S,0,sizeof S);
			dfs(temp,0);
			if(oy==0){
				ans+=(f(t)+1<=mx);
			}
			else if(oy==1){
				int tem=t;
				while(tem!=pre[s]){
					ans+=(f(tem)+1<=mx);
					t=pre[tem];
				}
			}
			temp=pre_1[temp];
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	n=read();
	for(int i=0;i<n-1;++i){
		x=read();
		y=read();
		g[x].push_back(y);
		g[y].push_back(x);
	}
	Q=read();
	while(Q--){
		s=read();
		t=read();
		ox=read();
		oy=read();
		mx=read();
		solve(s,t,ox,oy,mx);
		print(ans);
		putchar('\n');
	}
	return 0;
}
/*

Input#1:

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

Output#1:

1
0
1
1
0
1

*/