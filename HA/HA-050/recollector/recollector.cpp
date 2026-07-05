#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll in(){
	ll x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')f=(c=='-')?(-1):(f),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
} 
void out(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)out(x/10);
	putchar((x%10)^48);
}
const ll N=5005,mod=998244353;
int t,n;

struct edge{
	int nxt,to;
}e[N<<1];
int idx,head[N];
void add(int u,int v){
	e[++idx].to=v;
	e[idx].nxt=head[u];
	head[u]=idx;
}

struct node{
	int l;ll p;
}lpt[N];
bool cmp(node A,node B){
	return A.l<B.l;
}
int cnt;

vector<node> L[N];
vector<int> son;
vector<int> chs;
int sum[N];
ll edgep[N];
ll exgcd(ll a,ll b,ll &x,ll &y){
	if(b==0){
		x=1;y=0;
		return a;
	}
	ll res=exgcd(b,a%b,y,x);
	y-=a/b*x;
	return res;
}
ll ny(ll p){
	ll x=0,y=0;
	exgcd(p,mod,x,y);
	return x%mod;
}
void ft(int u,int i,ll l,ll p){
	if(i>=sum[u]){
		ll res=ny(l)*p%mod;
		for(int j=0;j<sum[u];j++){
			edgep[son[j]]=(edgep[son[j]]+chs[j]*res%mod)%mod;
		}
		return;
	}
	for(int j=0;j<L[son[i]].size();j++){
		chs.push_back(L[son[i]][j].l);
		ft(u,i+1,l+L[son[i]][j].l,p*L[son[i]][j].p%mod);
		chs.pop_back();
	}
}

void DFS(int u,int fa){
	//cout<<u<<" "<<fa<<"\n";
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa)continue;
		DFS(v,u);
		sum[u]++;
	}
	if(sum[u]==0){
		L[u].push_back({1,1});
		return;
	}
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa)continue;
		son.push_back(v);
	}
	ft(u,0,0,1);
	cnt=0;
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa)continue;
		for(int j=0;j<L[v].size();j++){
			lpt[++cnt]={L[v][j].l+1,L[v][j].p*edgep[v]%mod};
		}
		son.pop_back();
	}
	sort(lpt+1,lpt+1+cnt,cmp);
	int l=lpt[1].l,p=0;
	for(int i=1;i<=cnt;i++){
		if(l!=lpt[i].l){
			L[u].push_back({l,p});
			l=lpt[i].l;p=lpt[i].p;
		}else{
			p=(p+lpt[i].p)%mod;
		}
	}
	if(p!=0)L[u].push_back({l,p});
}
ll ans=0;
void ANS(int u,int fa){
	//cout<<"u"<<u<<" "<<edgep[u]<<"\n";
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa)continue;
		edgep[v]=(edgep[v]+edgep[u])%mod;
		ANS(v,u);
	}
	//cout<<"u"<<u<<" "<<(edgep[u]%mod+mod)%mod<<"\n";
	ans=(ans+edgep[u])%mod;
}
int main(){
	/*
	cout<<"1/3 "<<1*ny(3)<<"\n";
	cout<<"2/3 "<<2*ny(3)<<"\n";
	cout<<"1/2 "<<(1*ny(2)%mod+mod)%mod<<"\n";
	cout<<"5/6 "<<5*ny(6)<<"\n";
	cout<<"8/3 "<<8*ny(3)%mod<<"\n";	
	*/

	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=in();t=in();
	while(t--){
		idx=0;ans=0;
		n=in();
		int u,v;
		for(int i=1;i<n;i++){
			u=in();v=in();
			add(u,v);add(v,u);
		}
		DFS(1,1);
		for(int i=2;i<=n;i++){
			edgep[i]=((1-edgep[i])%mod+mod)%mod;
			//cout<<i<<" "<<(edgep[i]%mod+mod)%mod<<"\n";
		}
		ANS(1,1);
		out((ans%mod+mod)%mod);puts("");
		for(int i=1;i<=n;i++){
			head[i]=0;
			//cout<<edgep[i]<<"edge\n";
		    sum[i]=edgep[i]=0;
		    //cout<<i<<"\n";
		    //for(int j=0;j<L[i].size();j++){
		    //	cout<<L[i][j].l<<" "<<L[i][j].p<<"\n";
			//}
			//puts("");
			while(!L[i].empty())L[i].pop_back();	
		}
	}
	return 0;
}
