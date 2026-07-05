#include<bits/stdc++.h>

using namespace std;



int read(){
	int x = 0,y = 1;
	char ch = getchar();
	while(ch < '0'||ch > '9'){
		if(ch == '-') y = -1;
		ch = getchar();
	}
	while(ch >= '0'&&ch <= '9'){
		x = x*10+ch-'0';
		ch = getchar();
	}
	return x*y;
}

void print(int x){
	if(x < 0) putchar('-'),x = -x;
	char ch = x%10+'0';
	if(x > 9) print(x/10);
	putchar(ch);
}



int ceshidian;
bool checkcsd(int l,int r){
	return (l <= ceshidian&&ceshidian <= r); 
}



int n;
vector<int> e[100005];

void add(int x,int y){
	e[x].push_back(y);
}



int m;
int s,t,ox,oy,r;
int dep[100005];
int st[100005][20];

void dfs(int x,int fa){
	dep[x] = dep[fa]+1;
	st[x][0] = fa;
	for(int i = 1;i < 20;++ i)
		st[x][i] = st[st[x][i-1]][i-1];
	for(int _x = 0;_x < e[x].size();++ _x){
		int y = e[x][_x];
		if(y == fa) continue;
		dfs(y,x);
	}
}

int getlca(int x,int y){
	if(dep[x] < dep[y]) swap(x,y);
	for(int i = 19;i >= 0;-- i)
		if(dep[st[x][i]] >= dep[y])
			x = st[x][i];
	if(x == y) return x;
	for(int i = 19;i >= 0;-- i)
		if(st[x][i] != st[y][i])
			x = st[x][i],y = st[y][i];
	return st[x][0];
}



int bjc[2005][2005];
vector<int> sz[2005];
int mxdep[2005],depc[2005];

int bj(int x,int y){
	if(bjc[x][y] != 2) return bjc[x][y];
	//x < y 1
	//x > y -1
	//x = y 0
	if(sz[x].size() == 0&&sz[y].size() == 0)
		return bjc[x][y] = 0;
	int len = min(sz[x].size(),sz[y].size());
	for(int i = 0;i < len;++ i){
		int _ = bj(sz[x][i],sz[y][i]);
		if(_ == 1) return bjc[x][y] = 1;
		else if(_ == -1) return bjc[x][y] = -1;
	}
	if(sz[x].size() == sz[y].size())
		return bjc[x][y] = 0;
	if(sz[x].size() < sz[y].size())
		return bjc[x][y] = 1;
	else return bjc[x][y] = -1;
}

bool cmp(int x,int y){
	int _ = bj(x,y);
	//return x>y;
	if(_ == -1) return 1;
	return 0;
}

void calc(int x,int fa){
	for(int _x = 0;_x < e[x].size();++ _x){
		int y = e[x][_x];
		if(y == fa) continue;
		calc(y,x);
		for(int _ = 0;_ < sz[y].size();++ _)
			sz[x].push_back(sz[y][_]);
		sz[x].push_back(y);
	}
	sort(sz[x].begin(),sz[x].end(),cmp);
}

void dfs58(int x,int fa){
	mxdep[x] = dep[x] = dep[fa]+1;
	for(int _x = 0;_x < e[x].size();++ _x){
		int y = e[x][_x];
		if(y == fa) continue;
		dfs58(y,x);
		mxdep[x] = max(mxdep[x],mxdep[y]);
	}
	depc[x] = mxdep[x]-dep[x];
}



signed main(){
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ceshidian = read();n = read();
	for(int i = 1;i < n;++ i){
		int u,v;
		cin >> u >> v;
		add(u,v);add(v,u);
	}
	dfs(1,0);
	
	int rt = 0;
	for(int i = 1;i <= n;++ i)
		if(e[i].size() > 1) rt = i;
	
	m = read();
	while(m--){
		
		s = read(),t = read();
		ox = read(),oy = read();
		r = read();
		
		if(checkcsd(2,2)){
			if(ox == 0&&oy == 0){
				if(s != t) print(0);
				else print(1);
			}
			else if(ox == 0&&oy == 1){
				print(1);
			}
			else if(ox == 1&&oy == 0){
				print(1);
			}
			else if(ox == 1&&oy == 1){
				print(dep[s]+dep[t]-2*dep[getlca(s,t)]+1);
			}
		}
		
		else if(checkcsd(1,1)){
			vector<int> vx,vy;
			if(ox == 0) vx.push_back(s);
			else{
				vx.push_back(s);
				vx.push_back(t);
				if(s != rt&&t != rt)
					vx.push_back(rt);
			}
			if(oy == 0) vy.push_back(t);
			else{
				vy.push_back(s);
				vy.push_back(t);
				if(s != rt&&t != rt)
					vy.push_back(rt);
			}
			int sum = 0;
			for(int i = 0;i < vx.size();++ i){
				for(int j = 0;j < vy.size();++ j){
					//vx[i],vy[j]
					int rk = n+1;
					if(vx[i] == rt){
						if(vy[j] == rt) rk = 1;
						else rk = 2;
					}
					else{
						if(vy[j] == vx[i]) rk = 1;
						else if(vy[j] == rt) rk = 2;
						else rk = 3;
					}
					if(rk <= r) sum++;
				}
			}
			print(sum);
		}
		
		else if(checkcsd(3,4)){
			if(s == t) print(1);
			else{
				bool fid = 0;
				for(int i = 0;i < e[s].size();++ i){
					if(e[s][i] == t){
						fid = 1;
						break;
					}
				}
				if(!fid) print(0);
				else{
					print(1);
				}
			}
		}
		
		else if(checkcsd(5,8)){
			dfs58(s,0);
			for(int i = 1;i <= n;++ i)
				sz[i].clear();
			for(int i = 1;i <= n;++ i)
				for(int j = 1;j <= n;++ j){
					bjc[i][j] = 2;
					if(depc[i] != depc[j]){
						if(depc[i] < depc[j])
							bjc[i][j] = 1;
						else bjc[i][j] = -1;
					}
					if(i == j) bjc[i][j] = 0;
				}
			calc(s,0);
			int gs = 1;
			for(int i = 1;i <= n;++ i){
				if(i == t) continue;
				int _ = bj(i,t);
				if(_ == -1) gs++;
			}
			if(gs <= r) print(1);
			else print(0);
		}
		
		else if(checkcsd(3,11)){
			print(r%2);
		}
		
		putchar('\n');
		
	}
	
	return 0;
	
}
//16pts 
