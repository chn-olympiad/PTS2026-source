#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
const int MAXK = 20;
int n,s,t,o_x,o_y,r,c,siz[N],m,dep[N];
int f[N][MAXK];
vector<int>e[N],vec;
void dfs(int x,int fa){
	siz[x] = 1;
	for(int v : e[x]){
		if(v == fa)continue;
		dfs(v,x);
		siz[x] += siz[v];
	}
}
void dfs2(int x,int fa){
	dep[x] = dep[fa] + 1;
	f[x][0] = fa;
	for(int k = 1;k < MAXK;k ++){
		f[x][k] = f[f[x][k - 1]][k - 1];
	}
	for(int v : e[x]){
		if(v == fa)continue;
		dfs2(v,x);
	}
}
int LCA(int x,int y){
	if(dep[y] > dep[x])swap(x,y);
	for(int k = MAXK - 1;k >= 0;k --){
		if(dep[f[x][k]] >= dep[y]){
			x = f[x][k];
		}
	}
	for(int k = MAXK - 1;k >= 0;k --){
		if(f[x][k] != f[y][k]){
			x = f[x][k];
			y = f[y][k];
		}
	}
	if(x == y)return x;
	return f[x][0];
}
int path(int x,int y){
	return dep[x] + dep[y] - 2 * dep[LCA(x,y)] + 1;
}
bool cmp(int a,int b){
	return a > b;
}
/*
现在是 3.8 13:29 
感觉好伤感，明年再比赛就没有小马哥和孟欣 Q了  
为啥会这么快呢，从初一第一次参加夏令营，到现在仿佛就是转眼间的事
队友们一个个离去，现在两个学长也退役了
我竟然成年龄最大的了，唉我仍未知道该如何面对下一代 
也仍未知道是否我坚持下去是对的
5个小时，我想了很多，或许这些都是命中注定的，我为什么就一定要走那条似乎是标准完美的道路呢
我并不知道死后会不会重生
但我冥冥之中觉得这条道路就是我的
我愿意走下去，为啥就一定要成为那样的标准呢  
*/
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0); 
	
	cin >> c;
	cin >> n;
	for(int i = 1;i < n;i ++){
		int u,v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs2(1,0);
	
	cin >> m;
	for(int _ = 1;_ <= m;_ ++){
	    cin >> s >> t >> o_x >> o_y >> r;
		if(c == 3 || c == 4){
			if(o_x == 0 && o_y == 0){
				if(s == t){
					cout << "1\n";
				}
				else cout << "0\n";
			}
			else if(o_x == 1 && o_y == 0){
				cout << "1\n";
			}
			else if(o_x == 0 && o_y == 1){
				cout << "1\n";
			}
			else if(o_x == 1 && o_y == 1){
				cout << path(s,t) << "\n";
			}
		}
		else{
			dfs(s,0);
			for(int i = 1;i <= n;i ++){
				vec.push_back(siz[i] - 1);
			}
			
			sort(vec.begin(),vec.end(),cmp);
			
			int tot = 0;
			for(int i = 0;i < vec.size();i ++){
				tot ++;
				if(vec[i] == siz[t] - 1)break;
			}
			
			if(tot <= r)cout << "1\n";
			else cout << "0\n";
	        for(int i = 1;i <= n;i ++)siz[i] = 0;
			vec.clear();
		}
	}
	
	
	

	
	
	return 0;
} 
