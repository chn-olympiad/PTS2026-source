#include<bits/stdc++.h>
using namespace std;
const int maxn = 1e5 + 10;
vector<int> e[maxn];
struct cmp{
	bool operator()(int x,int y);
};
multiset<int,cmp> s[maxn];
bool cmp::operator()(int x,int y){
	auto a = s[x].begin();
	auto b = s[y].begin();
	while(a != s[x].end() && b != s[y].end() && *a != *b)++a,++b;
	if(a == s[x].end() || b == s[y].end())return a != s[x].end();
	return cmp{}(*a,*b); 
}
int dep[maxn],fa[maxn];
void dfs2(int x){
	dep[x] = dep[fa[x]] + 1;
	for(int i:e[x])
		if(fa[x] != i){
			fa[i] = x;
			dfs2(i);
		}
}
bool vis[maxn];
void dfs(int x){
	s[x].clear();
	vis[x] = true;
	for(int i:e[x])
		if(!vis[i]){
			dfs(i);
			if(s[x].size() > s[i].size())swap(s[x],s[i]);
			s[x].insert(i);
			s[x].insert(s[i].begin(),s[i].end());
		}
	vis[x] = false;
}
int f(int a,int b){
	int ans = 1;
	for(int i:s[a]){
		++ans;
		if(i == b)break;
	}
	return ans;
}
int g(int d,int a,int b,int r){
	dfs(d);
	int prans = 0;
	if(dep[a] > dep[b])swap(a,b);
	while(dep[b] > dep[a]){
		prans += f(d,b) <= r;
		b = fa[b];
	}
	while(a != b){
		prans += f(d,a) <= r;
		prans += f(d,b) <= r;
		a = fa[a];
		b = fa[b];
	}
	prans += f(d,a) <= r;
	return prans;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n;
	scanf("%d%d",&c,&n);
	for(int i = 1;i < n;i++){
		int u,s;
		scanf("%d%d",&u,&s);
		e[u].push_back(s);
		e[s].push_back(u);
	}
	dfs2(1);
	int m;
	scanf("%d",&m);
	while(m--){
		int a,b,x,y,r;
		scanf("%d%d%d%d%d",&a,&b,&x,&y,&r);
		if(dep[a] > dep[b])swap(a,b);
		if(!x && !y){
			dfs(a);
			printf("%d\n",f(a,b) <= r);
		}
		else if(!x && y)
			printf("%d\n",g(a,a,b,r));
		else if(x && !y){
			int prans = 0;
			int c = b;
			while(dep[c] > dep[a]){
				dfs(c);
				prans += f(c,b) <= r;
				c = fa[c];
			}
			while(a != c){
				dfs(a);
				prans += (f(a,b) <= r);
				dfs(c);
				prans += (f(c,b) <= r);
				a = fa[a];
				c = fa[c];
			}
			dfs(a);
			prans += f(a,b) <= r;
			printf("%d\n",prans);
		}
		else{
			int c = a,d = b;
			dfs(a);
			int prans = 0;
			while(dep[d] > dep[c]){
				prans += g(d,a,b,r);
				d = fa[d];
			}
			while(c != d){
				prans += g(c,a,b,r) + g(d,a,b,r);
				c = fa[c],d = fa[d];
			}
			printf("%d\n",prans + g(c,a,b,r));
		}
	} 
}
