#include <iostream>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
#define i128 __int128
using namespace std;
int read(){
	int x=0,f=1;char ch = getchar();
	while(ch>'9'||ch<'0'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
const int N = 1e5+5;
const int K = 17;
int n,c,m;
vector<int>E[N];
int ff1(int x,int y,int rt){//A 性质的 f 
	if(x==rt){
		return 2-(y==x);
	}
	if(x==y){
		return 1;
	}
	return 2+(y!=rt);
}
int S[N],T[N],a,b;
void init1(){
	int rt = 0;
	for(int i=1;i<=n;i++){
		if(E[i].size()==n-1){
			rt = i;
		}
	}
	while(m--){
		int s,t,x,y,r;
		s = read();t = read();x = read();y = read();r = read();
		int ans = 0;
		a=0,b=0;
		S[++a] = s;
		if(x==1&&t!=s){
			S[++a] = t;
			if(t!=rt&&s!=rt){
				S[++a] = rt;
			}
		}
		T[++b] = t;
		if(y==1&&t!=s){
			T[++b] = s;
			if(s!=rt&&t!=rt){
				T[++b] = rt;
			}
		}
		for(int i=1;i<=a;i++){
			for(int j=1;j<=b;j++){
				ans+=ff1(S[i],T[j],rt)<=r;
			}
		}
//		if(!ans){
//			cout<<"ST:"<<s<<" "<<t<<" "<<x<<" "<<y<<" "<<r<<"\n";
//			for(int i=1;i<=a;i++){
//				cout<<"I:"<<i<<" "<<S[i]<<"\n";
//			}
//			for(int i=1;i<=b;i++){
//				cout<<"J:"<<i<<" "<<T[i]<<"\n";
//			}
//			break;
//		}
		cout<<ans<<"\n";
	}
}
int dep[N],fa[N],dfn[N],ct,lg[N];
int Min(int u,int v){
	return dep[u]<dep[v]?u:v;
}
int ST[K][N];
int Lca(int u,int v){
	if(u==v){
		return u;
	}
	u = dfn[u];v = dfn[v];
	if(u>v){
		swap(u,v);
	}
	u++;
	int k = lg[v-u+1];
	return fa[Min(ST[k][u],ST[k][v-(1<<k)+1])];
}
void dfs(int u,int f){
	dep[u] = dep[f]+1;
	fa[u] = f;dfn[u] = ++ct;
	for(int x:E[u]){
		if(x==f){
			continue;
		}
		dfs(x,u);
	}
}
int dis(int u,int v){
	int L = Lca(u,v);
	return dep[u]+dep[v]-dep[L]-dep[fa[L]];
}
void init2(){
	while(m--){
		int s,t,x,y,r;
		s = read();t = read();x = read();y = read();r = read();
		if(s==t&&r==1){
			cout<<1<<"\n";
		}else{
			if(x&&y){
				cout<<dis(s,t)<<"\n";
			}else if(x||y){
				cout<<1<<"\n";
			}else{
				cout<<0<<"\n";
			}
		}
//		cout<<"ST:"<<s<<" "<<t<<" "<<Lca(s,t)<<" "<<dis(s,t)<<" "<<dep[s]<<" "<<dep[t]<<" "<<dep[Lca(s,t)]<<"\n";
//		break;
	}
}
vector<int>val[N],tmp;
int pan[2005][2005];
int chk(int u,int v){//0 表示未知 1 u<v 2 u>v 3 u=v
	int szu = val[u].size(),szv = val[v].size();
//	cout<<"UV:"<<u<<" "<<v<<" "<<szu<<" "<<szv<<"\n";
	if(pan[u][v]!=0){
		return pan[u][v];
	}
	if(!szu||!szv){
		if(!szu&&!szv){
			return pan[u][v] = 3;
		}else if(!szu){
			return pan[u][v] = 1;
		}else{
			return pan[u][v] = 2;
		}
	}
	for(int i=0;i<min(szu,szv);i++){
		int z = chk(val[u][i],val[v][i]);
		if(z!=3){
			return pan[u][v] = z;
		}
	}
	if(szu==szv){
		return pan[u][v] = 3;
	}
	if(szu<szv){
		return pan[u][v] = 1;
	}
	return pan[u][v] = 2;
}
void Calc(int u,int f){
	for(int x:E[u]){
		if(x==f){
			continue;
		}
		Calc(x,u);
	}
//	cout<<"UF:"<<u<<" "<<f<<"\n";
	for(int x:E[u]){
		if(x==f){
			continue;
		}
		tmp.clear();
		int szu = val[u].size(),szx = val[x].size();
		int l=0,r=0;bool flg = 0;
		while(l!=szu||r!=szx||!flg){
			int R = flg?((r==szx)?-1:val[x][r]):x;
//			cout<<"LR:"<<l<<" "<<r<<" "<<R<<" "<<szu<<" "<<szx<<"\n";
			if(l!=szu&&(R==-1||chk(val[u][l],R)!=1)){
				tmp.push_back(val[u][l]);l++;
			}else{
//					cout<<"LR:"<<l<<" "<<r<<" "<<R<<"\n";
				tmp.push_back(R);
				if(R==x){
					flg = 1;
				}else{
					r++;
				}
				
			}
		}
		val[u] = tmp;
	}
}
int rk[2005][2005];
void calc(int rt){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			pan[i][j] = 0;
		}
		pan[i][i] = 3;
		val[i].clear();
	}
//	cout<<"C:"<<rt<<"\n";
	Calc(rt,0);
	rk[rt][rt] = 1;
	int lst = 0;
	int ct = 1;
	for(int x:val[rt]){
		ct++;
		if(lst&&chk(lst,x)==3){
			rk[rt][x] = rk[rt][lst];
		}else{
			rk[rt][x] = ct;
		}
		lst = x;
	}
//	cout<<"RT:"<<rt<<"\n";
//	for(int i=1;i<=n;i++){
//		cout<<rk[rt][i]<<" ";
//	}
//	cout<<"\n";
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n;j++){
//			cout<<chk(i,j)<<" ";
//		}
//		cout<<"\n";
//	}
//	for(int i=1;i<=n;i++){
//		cout<<"I:"<<i<<"\n";
//		for(int x:val[i]){
//			cout<<x<<" ";
//		}
//		cout<<"\n";
//	}
}
void init3(){
//	cout<<"??????\n";
	for(int i=1;i<=n;i++){
		calc(i);
	}
	while(m--){
		int s,t,x,y,r;
		s = read();t = read();x = read();y = read();r = read();
		a = b = 0;
		int L = Lca(s,t);
		if(x){
			int u = s,v = t;
			while(u!=L){
				S[++a] = u;
				u = fa[u];
			}
			while(v!=L){
				S[++a] = v;
				v = fa[v];
			}
			S[++a] = L;
		}else{
			S[++a] = s;
		}
		if(y){
			int u = s,v = t;
			while(u!=L){
				T[++b] = u;
				u = fa[u];
			}
			while(v!=L){
				T[++b] = v;
				v = fa[v];
			}
			T[++b] = L;
		}else{
			T[++b] = t;
		}
		int ans = 0;
		for(int i=1;i<=a;i++){
			for(int j=1;j<=b;j++){
				ans+=rk[S[i]][T[j]]<=r;
			}
		}
		cout<<ans<<"\n";
	}
}
int nxt[N];
void upd(int u,int f){
	nxt[u] = f;
	for(int x:E[u]){
		if(x==f){
			continue;
		}
		upd(x,u);
	}
}
i128 num[N],bas=10;
void Find(int u,int f){
	for(int x:E[u]){
		if(x==f){
			continue;
		}
		Find(x,u);
	}
	if(E[u].size()-(f!=0)==0){
		num[u] = 1;
	}else{
		for(int x:E[u]){
			if(x==f){
				continue;
			}
			num[u]+=num[x];
		}
		num[u]*=bas;
	}
}
void init4(){
	int u=1;
	for(int i=1;i<=n;i++){
		if(dep[i]>dep[u]){
			u = i;
		}
	}
	ct = 0;dep[0] = 0;
	dfs(u,0);
	int v = 1;
	for(int i=1;i<=n;i++){
		if(dep[i]>dep[v]){
			v = i;
		}
	}
	lg[0] = -1;
	for(int i=1;i<=n;i++){
		lg[i] = lg[i>>1]+1;
		ST[0][dfn[i]] = i;
	}
	for(int i=1;i<K;i++){
		for(int j=1;j+(1<<i)-1<=n;j++){
			ST[i][j] = Min(ST[i-1][j],ST[i-1][j+(1<<(i-1))]);
		}
	}
	if(dis(u,v)%2==0){
		int D = dis(u,v);
		int x = 0,y = 0;
		for(int i=1;i<=n;i++){
			int vl = max(dis(u,i),dis(v,i));
			if(vl==D/2+1){
				if(!x){
					x = i;
				}else{
					y = i;
				}
			}
		}
		upd(x,0);
		nxt[x] = y;
	}else{
		int D = dis(u,v);
		int x = 0;
		for(int i=1;i<=n;i++){
			int vl = max(dis(u,i),dis(v,i));
			if(vl==D/2+1){
				x = i;
			}
		}
		upd(x,0);
		Find(x,0);
		nxt[x] = E[x][0];
		for(int y:E[x]){
			if(num[y]>num[nxt[x]]){
				nxt[x] = y;
			}
		}
	}
	while(m--){
		int s,t,x,y,r;
		s = read();t = read();x = read();y = read();r = read();
		if(!x&&!y){
			int ans = (s==t)&&(r>=1);
			ans+=(t==nxt[s])&&(r>=2);
			cout<<ans<<"\n";
		}else{
			cout<<0<<"\n";
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c = read();
	n = read();
	for(int i=1;i<n;i++){
		int u,v;
		u = read();v = read();
		E[u].push_back(v);
		E[v].push_back(u);
	}
	m = read();
	if(c==1){
		init1();
		return 0;
	}
	dfs(1,0);
	lg[0] = -1;
	for(int i=1;i<=n;i++){
		lg[i] = lg[i>>1]+1;
		ST[0][dfn[i]] = i;
	}
	for(int i=1;i<K;i++){
		for(int j=1;j+(1<<i)-1<=n;j++){
			ST[i][j] = Min(ST[i-1][j],ST[i-1][j+(1<<(i-1))]);
		}
	}
	if(c==2){
		init2();
		return 0;
	}
	if(c==5||c==6){
		init3();
		return 0;
	}
	if(c==3||c==4){
		init4();
		return 0;
	}
	init3();
	return 0;
}
