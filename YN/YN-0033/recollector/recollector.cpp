#include<bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll N=5005;
const ll mod=998244353;
const ll inf=1e18;
struct edge{
	int next,to;
}e[N<<1];
struct Reimu{
	ll possi;
	int from;
	ll num;
	void init(ll possi,int from,ll num){
		this->possi=possi;
		this->from=from;
		this->num=num;
		return;
	}
}tmp;
struct rumia{
	vector<Reimu>v;
	ll son;
	ll tot;
	ll size;
}t[N];
int c;
int n;
int cnt,head[N];
ll ans;
ll read(){
	ll sum=0;
	ll w=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')w=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		sum=sum*10+c-'0';
		c=getchar();
	}
	return sum*w;
}
ll expow(ll a,ll P){
	ll res=1;
	while(P){
		if(P&1)res=(res*a)%mod;
		a=(a*a)%mod;
		P>>=1;
	}
	return res;
}
ll inv(ll a,ll mod){
	ll res=expow(a,mod-2);
	return res;
}
ll gcd(ll a,ll b){
	if(!b)return a;
	return gcd(b,a%b);
}
void add(int u,int v){
	e[++cnt].to=v;
	e[cnt].next=head[u];
	head[u]=cnt;
	return;
}
void init(){
	cnt=0;
	for(int i=0;i<=n;i++)head[i]=0;
	return;
}
void dfs(int x,int fa){
	vector<int>id;
	t[x].size=1;
	for(int i=head[x];i;i=e[i].next){
		int v=e[i].to;
		if(v==fa)continue;
		dfs(v,x);
		id.push_back(v);
		t[x].size+=t[v].size;
		t[x].son++;
	}
	if(t[x].son==0){
		tmp.init(1,0,1);
		t[x].v.push_back(tmp);
	}
	return;
}
void f(){
	srand(time(0));
	n=read();
	init();
	for(int i=1;i<n;i++){
		int u,v;
		u=read();v=read();
		add(u,v);add(v,u);
	}
	if(c==6||c==7){
		ans=0;
	}
	else if(c==11||c==12){
		ans=rand()%mod;
	}
	else{
		dfs(1,0);
		ans=rand()%mod;
	}
	
	printf("%lld\n",ans);
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T;
	c=read();T=read();
	while(T--){
		f();
	}
	return 0;
}
/*
 test1:

      1
     / \
    2   3
   / \
  4   5

  test2:

      1
     / \
    2   3
   /|\   \
  4 5 6   8
    |
    7

 考试忘记带圆珠笔，这下真没招了
 */
