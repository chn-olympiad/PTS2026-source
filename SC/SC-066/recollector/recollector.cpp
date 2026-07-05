#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll mod=998244353;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch<='9'&&ch>='0'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
ll qw(ll x,ll y){
	ll res=1;
	while(y){
//		cout<<y<<"??"<<res<<endl;
		if(y&1){
			res=res*x%mod;
		}
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
int c,t;
int n;
struct op{
	int v,net;
}e[1010];
int h[510],tot;
int x,y;
void add(int u,int v){
	e[++tot].v=v,e[tot].net=h[u];
	h[u]=tot;
}
int dep[510],len[510];//长度
int ch[510];//是否选择
int xu[510],xlen;//处理顺序
vector<int> son[510];
int xson[510];//儿子多少;
int fa[510];
int zlen[510];//儿子总长
ll ans=0,gl=0;
int cnt=0;
void cl(){
	tot=0,xlen=0;
	ans=0,cnt=0;
	for(int i=0;i<=n;i++){
		ch[i]=xu[i]=dep[i]=len[i]=h[i]=0;
		xson[i]=0;
		son[i].clear();
	}
}
queue<int> io;
void buil(){
	io.push(1);
	dep[1]=1;
	while(!io.empty()){
		x=io.front();
		xu[++xlen]=x;
		io.pop();
		for(int i=h[x];i;i=e[i].net){
			y=e[i].v;
			if(dep[y]==0) fa[y]=x,xson[x]++,son[x].push_back(y),io.push(y),dep[y]=dep[x]+1;
		}
	}
}

void di(int o,int w){
	ans=(ans+gl*w)%mod;
	for(int i=0;i<xson[o];i++){
		if(ch[o]-1!=i){
			di(son[o][i],w+1);
		}
		else di(son[o][i],w);
	}
}
void dd(){
	gl=1;
	cnt++;
//	cout<<cnt<<"标记"<<endl;
	for(int i=n;i>=1;i--){
		int o=xu[i];
//		cout<<o<<" "<<fa[o]<<" "<<ch[o]<<" "<<gl<<"???"<<endl;
		if(xson[o]==0) len[o]=1;
		else{
			len[o]=len[son[o][ch[o]-1]]+1;
			if(xson[o]!=1){
				gl=gl*(len[o]-1)%mod;
				gl=gl*(qw((ll)zlen[o],mod-2))%mod;
			}
		}
		zlen[fa[o]]+=len[o];
//		cout<<gl<<" "<<len[o]<<" "<<zlen[o]<<endl;
	}
//	cout<<gl<<"??"<<qw(6,mod-2)<<endl;
	di(1,0);
//	cout<<"!!!!!"<<cnt<<endl;
//	for(int i=1;i<=n;i++){
//		cout<<ch[i]<<" "<<len[i]<<endl;
//	}
//	cout<<endl;
//	exit(0);
	for(int i=1;i<=n;i++) len[i]=zlen[i]=0;
}
void qu(int o){
//	cout<<o<<"??"<<endl;
	if(o==n+1){
		dd();
		return;
	}
	if(!xson[o]){
		qu(o+1);
	}
	else{
		for(int i=1;i<=xson[o];i++){
			ch[o]=i;
			qu(o+1);
		}
	}
	
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	while(t--){
//		cout<<"!!!"<<endl;
		n=read();
		cl();
		for(int i=1;i<n;i++){
			x=read(),y=read();
			add(x,y),add(y,x);
		}
		if(n>20){
			printf("0\n");
			continue;
		}
		buil();
//		cout<<endl;
//		for(int i=1;i<=n;i++){
//			cout<<xu[i]<<" "<<dep[xu[i]]<<endl;
//		}
//		for(int i=1;i<=n;i++){
//			cout<<":"<<i<<" "<<(int)son[i].size()<<endl;
//			for(int j=0;j<(int)son[i].size();j++){
//				cout<<son[i][j]<<" ";
//			}
//			cout<<endl;
//		}
//		for(int i=1;i<=n;i++){
//			cout<<xson[i]<<"!!!"<<endl;
//		}
		qu(1);
//		ans=ans*qw((ll)cnt,mod-2)%mod;
		printf("%lld\n",ans);
	}
	return 0;
}