#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fir first
#define sec second
using namespace std;
namespace FastIO{
	template<class T>
	T read(T&x){
		x=0;bool f=false;char ch=getchar();
		while(!isdigit(ch)) f|=!(ch^'-'),ch=getchar();
		while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch&0xF),ch=getchar();
		if(f) x=-x;return ch;
	}template<class T>
	void write(T x,char ch=' '){
		if(x<0) putchar('-'),x=-x;
		char c[42];int cnt=0;
		while(x>9) c[cnt++]=x%10+'0',x/=10;c[cnt++]=x+'0';
		while(cnt) putchar(c[--cnt]);putchar(ch);
	}
}
using namespace FastIO;
const int N=1e5+10;
struct chain_forward_star{int nxt,to;}edge[N<<1];
int head[N],fa[N],siz[N],dep[N],s[N],rt,n,m,Tid,ecnt; 
pii rk[N];
inline void add(int u,int v){edge[++ecnt]={head[u],v},head[u]=ecnt;}
void dfs1(int u,int pre){
	dep[u]=1,siz[u]=1;
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].to;
		if(v==pre) continue;
		dfs1(v,u),siz[u]+=siz[v],dep[u]=max(dep[u],dep[v]+1);
	}
}
void dfs2(int u,int pre){
	fa[u]=pre;
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].to;
		if(v!=pre) dfs2(v,u);
	}
}
vector<int>get_pos(int x,int y){
	vector<int>pos;
	dfs2(x,0);
	for(int i=y;i;i=fa[i]) pos.emplace_back(i);
	return pos;
}
vector<int>invincible(int x,int y){
	vector<int>vec;
	vec.emplace_back(x);
	if(x!=y) vec.emplace_back(y);
	if(x!=rt&&y!=rt) vec.emplace_back(rt);
	return vec;
}
int solve(int x,vector<int>pos,int r){
	dfs1(x,0);
	for(int i=1;i<=n;i++) rk[i]={dep[i],siz[i]};
	sort(rk+1,rk+n+1,[](pii x,pii y){return x>y;});
	pii lim=rk[r];int res=0;
	for(int i:pos) res+=(make_pair(dep[i],siz[i])>=lim);
	return res; 
}
int furry(int x,vector<int>pos,int r){
	int res=0;
	if(x==rt){
		for(int i:pos){
			if(i==x) res+=(r>=1);
			else res+=(r>=2);
		}
	}
	else{
		for(int i:pos){
			if(i==x) res+=(r>=1);
			else if(i==rt) res+=(r>=2);
			else res+=(r>=3);
		}
	}
	return res;
}
void Valerain_Teach(){
	for(int i=1;i<=n;i++){
		if(s[i]==n-1){rt=i;break;}
	}
	for(int s,t,ox,oy,r;m--;){
		read(s),read(t),read(ox),read(oy),read(r);
		vector<int>vec,rt;
		if(oy) vec=invincible(s,t);
		else vec.emplace_back(t);
		if(ox) rt=invincible(s,t);
		else rt.emplace_back(s);
		ll ans=0;
		for(int x:rt) ans+=furry(x,vec,r);
		write(ans,'\n');
	}
}
void Sexy_Foxy(){
	for(int s,t,ox,oy,r;m--;){
		read(s),read(t),read(ox),read(oy),read(r);
		vector<int>vec,rt;
		if(oy) vec=get_pos(s,t);
		else vec.emplace_back(t);
		ll ans=0;
		if(ox) rt=get_pos(s,t);
		else rt.emplace_back(s);
		for(int x:rt) ans+=solve(x,vec,r);
		write(ans,'\n');
	}	
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(Tid),read(n);
	for(int x,y,t=n;--t;){
		read(x),read(y);
		add(x,y),add(y,x);
		if(Tid==1) s[x]++,s[y]++;
	}
	read(m);
	if(Tid==1) Valerain_Teach();
	else Sexy_Foxy();
	fclose(stdin);fclose(stdout);
	return 0;
}
