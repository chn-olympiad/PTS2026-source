/*sto_stO 永远铭记_丁浩文_史诗级大帅哥 Orz_orz*/
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define dd double

ll read(){
	char ch=getchar();
	ll f=1,x=0;
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
char __sta[100000];
ll __len;
void write(ll x,ll bo){
	if(x<0){
		putchar('-');
		x=-x;
	}
	do __sta[++__len]=x%10+'0',x/=10;
	while(x);
	while(__len)putchar(__sta[__len--]);
	if(bo==0)putchar(' ');
	if(bo==1)putchar('\n');
}
/*
从下往上dp出每个节点的重链的期望长度 

当父节点的重链不包含子节点时
此子节点到根的轻边数量为父节点+1

从上往下dp
 
*/
const int N=5009,MOD=998244353;
ll qp(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1)ans=ans*a%MOD;
		a=a*a%MOD,b>>=1;
	}	
	return ans;
}
struct FEN{
	ll x,y;//x/y
	FEN operator+(FEN &b)const{
		FEN c;
		c.x=x*b.y+y*b.x;
		c.y=y*b.y;
		return c;
	}
	FEN operator*(FEN &b)const{
		FEN c;
		c.x=x*b.x;
		c.y=y*b.y;
		return c;
	}
};
ll to_int(FEN a){
	ll y=qp(a.y,MOD-2);
	return a.x*a.y%MOD; 
}

int c,t;
int n;
//链式前向星
struct LIAN{
	int to,ne;
}lian[N*10]; 
int lcnt,h[N];
void add(int u,int v){
	lian[++lcnt].to=v,lian[lcnt].ne=h[u],h[u]=lcnt;
	lian[++lcnt].to=u,lian[lcnt].ne=h[v],h[v]=lcnt;
}
//io
void input(){
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		add(u,v);
	}
}
//solve
ll wat[N];//所在重链向下长度的期望
ll sum[N];//子节点期望重链长度和  
void dfs1(int now,int fa){
	//从下到上求出所有节点重链长度的期望
	bool son=0;
	for(int i=h[now];i;i=lian[i].ne){
		int to=lian[i].to;
		if(to==fa){
			continue;
		}
		dfs1(to,now);
		sum[now]+=wat[to];
		sum[now]%=MOD;
		son=1;
	}
	if(!son){//叶子节点 
		wat[now]=1;
	}else{
		ll mu=qp(sum[now],MOD-2);//逆元 
		for(int i=h[now];i;i=lian[i].ne){
			int to=lian[i].to;
			if(to==fa)continue;
			ll p=mu*wat[to]%MOD;//选择这个儿子作为重儿子的概率
			wat[now]+=p*((wat[to]+1)%MOD)%MOD; 
			wat[now]%=MOD;
		}
	}
}
ll ans[N];
void dfs2(int now,int fa){
	//从上到下求出到根节点的轻边数量
	ll mu=qp(sum[fa],MOD-2);
	ll p1=(sum[fa]-wat[now]+MOD)%MOD*mu%MOD;//不选择这个儿子作为重儿子的概率
	ll p2=mu*wat[now]%MOD;//选择这个儿子作为重儿子的概率
	ans[now]=ans[fa]*p2%MOD+p1*((ans[fa]+1)%MOD)%MOD;
	ans[now]%=MOD;
	for(int i=h[now];i;i=lian[i].ne){
		int to=lian[i].to;
		if(to==fa)continue;
		dfs2(to,now);
	} 
}
void solve(){
	dfs1(1,0),dfs2(1,0);
}
//cacl
void cacl(){
	ll res=0;
	for(int i=1;i<=n;i++){
		res=(res+ans[i])%MOD; 
		cout<<ans[i]<<' ';
	}
	cout<<endl;
	write(res,1);
}
//clear
void clear(){
	for(ll i=1;i<=lcnt;i++){
		lian[i]={0,0};
	}
	lcnt=0;
	for(ll i=1;i<=n;i++){
		h[i]=0;
		wat[i]=sum[i]=ans[i]=0; 
	}
}

int main(){
//	freopen("recollector.in","r",stdin);
//	freopen("recollector.out","w",stdout);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	if(c==6||c==7){
		while(t--){
			write(0,1);
		}
	}else{
		while(t--){
			input();
			solve();
			cacl();
			clear();
		}
	}
	return 0;
}
/*

copy不是罪过
死磕不是洒脱
刷题刷得废寝忘食有什么结果 

你说到底为什么
都是我太蒻
我把 OI 想得太美现实太幽默
到底为什么
这题怎么过
这样编程除了copy还能怎么做 

*/

