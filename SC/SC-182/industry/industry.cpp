#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read(){
	int ans=0,j=1;
	char c=getchar();
	while(c>'9' or c<'0'){
		if(c=='-')j=-1;
		c=getchar();
	}
	while(c>='0' and c<='9'){
		ans=(ans<<1)+(ans<<3)+c-'0';
		c=getchar();
	}
	return ans*j;
}
inline void write(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar('0'+x%10);
}
const int N=1e5+5;
int C,n,m;

int ver[N<<1],head[N],ne[N<<1],all;
inline void ins(int x,int y){
	ver[++all]=y,ne[all]=head[x],head[x]=all;
}

int rt,cnt[N];
inline int get_cnt(int s,int t,int r){//ox=oy=0
	if(s==rt){//菊花 
		if(t==s)return 1;
		else if(r>=2)return 1;//所有数字都在前两层
		else return 0;
	}else{//单边菊花 
		if(t==s)return 1;
		else if(r>=2 and t==rt)return 1;//第二层是rt
		else if(r>=3)return 1;
		else return 0;
	}
}
inline void solve1(){
	n=read();
	for(int i=1;i<n;++i){
		int x=read(),y=read();
		ins(x,y),ins(y,x);
		++cnt[x],++cnt[y];
	}
	for(int i=1;i<=n;++i)
		if(cnt[i]==n-1)
			{rt=i;break;}
	m=read();
	while(m--){
		int ans=0;
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		if(s==t)ox=0,oy=0;//如果两个点相等当把链当作点来处理 
		if(!ox and !oy)//指定根节点s和查询点 t
			ans+=get_cnt(s,t,r);
		else if(!ox and oy){//指定根节点和查询链 
			ans+=get_cnt(s,s,r)+get_cnt(s,t,r);
			if(s!=rt and t!=rt)ans+=get_cnt(s,rt,r);
		}else if(ox and !oy){
			ans+=get_cnt(s,t,r)+get_cnt(t,t,r);
			if(s!=rt and t!=rt)ans+=get_cnt(rt,t,r);
		}else{
			ans+=get_cnt(s,s,r)+get_cnt(s,t,r)+get_cnt(t,s,r)+get_cnt(t,t,r);
			if(s!=rt and t!=rt)
				ans+=get_cnt(s,rt,r)+get_cnt(t,rt,r)+get_cnt(rt,s,r)+get_cnt(rt,t,r)+get_cnt(rt,rt,r);
		}
		write(ans),putchar(10);
	}
}

int dep[N],jp[N][20];
inline void pre(int x,int fa){
	dep[x]=dep[fa]+1,jp[x][0]=fa;
	for(int i=1;i<=18;++i)
		jp[x][i]=jp[jp[x][i-1]][i-1];
	for(int i=head[x];i;i=ne[i]){
		int y=ver[i];
		if(y==fa)continue;
		pre(y,x);
	}
}
inline int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=18;i>=0;--i)
		if(dep[jp[x][i]]>=dep[y])
			x=jp[x][i];
	if(x==y)return x;
	for(int i=18;i>=0;--i)
		if(jp[x][i]!=jp[y][i])
			x=jp[x][i],y=jp[y][i];
	return jp[x][0];
}
inline int dis(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)];
}
inline void solve2(){
	n=read();
	for(int i=1;i<n;++i){
		int x=read(),y=read();
		ins(x,y),ins(y,x); 
	}
	pre(1,0); 
	m=read();
	while(m--){
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		if(!ox and !oy){
			if(s==t)puts("1");
			else puts("0");
		}
		else if(!ox and oy)
			puts("1");
		else if(ox and !oy)
			puts("1");
		else
			write(dis(s,t)+1),putchar(10);
	}
}

int mxdep[N];
unordered_map<int,int>res[N];
vector<int> v[N],w[N];
inline int bg(int x,int y){//获得x,y的大小关系，1相等2x大3y大 
	if(x==y)return 1;
	if(res[x][y])return res[x][y];
	int ret=1;
	if(mxdep[x]!=mxdep[y]){
		if(mxdep[x]>mxdep[y])
			ret=2;
		else ret=3;
		res[x][y]=ret;
		return ret;
	}
	for(int i=0;i<min(v[x].size(),v[y].size());++i){
		int g=bg(v[x][i],v[y][i]);
		if(g>1){
			ret=g;
			break;
		}
	}
	if(ret==1 and v[x].size()!=v[y].size()){
		if(v[x].size()>v[y].size())
			ret=2;
		else ret=3;
	}
	res[x][y]=ret;
	return ret;
}
inline bool cmp(int x,int y){
	int g=bg(x,y);
	if(g==2)return 1;
	else if(g==1)return x<y; 
	return 0;
}
inline bool depare(int x,int y){
	return dep[x]>dep[y];
}
inline void dfs(int x,int fa){
	dep[x]=dep[fa]+1,mxdep[x]=dep[x];
	for(int i=0;i<v[x].size();++i){
		int y=v[x][i];
		if(y==fa)continue;
		dfs(y,x),mxdep[x]=max(mxdep[x],mxdep[y]);
	}
	sort(v[x].begin(),v[x].end(),depare);
	if(v[x][v[x].size()-1]==fa)
		v[x].pop_back();
	sort(v[x].begin(),v[x].end(),cmp); 
}

inline void solve3(){
	n=read();
	for(int i=1;i<n;++i){
		int x=read(),y=read();
		w[x].push_back(y),
		w[y].push_back(x);
	}
	m=read();
	while(m--){
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		for(int i=1;i<=n;++i)
			v[i]=w[i],
			res[i].clear(),mxdep[i]=dep[i]=0;
		dfs(s,0);
		for(int i=1;i<=n;++i)
			mxdep[i]-=dep[i];
		v[0].clear();
		for(int i=1;i<=n;++i)
			v[0].push_back(i);
		sort(v[0].begin(),v[0].end(),cmp);
		if(bg(t,v[0][r-1])<=2)puts("1");
		else puts("0");
	}
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	C=read();
	if(C==1)solve1();
	if(C==2)solve2();
	if(C>=3)solve3();
	return 0;
}
/*
0
23
13 12
18 8
17 15
4 7
17 9
1 11
23 14
23 16
7 21
11 22
19 7
13 20
15 6
5 14
1 23
7 5
10 19
17 8
13 22
20 6
9 3
4 2
10000
9 16 0 0 8
18 5 0 0 13

*/