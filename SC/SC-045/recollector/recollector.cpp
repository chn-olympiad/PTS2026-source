#include<bits/stdc++.h>
using namespace std;
const int N=5005,P=998244353;
typedef long long ll;
ll qpow(ll a,ll b){
//	return 0;
	ll res=1;
	while(b){
		if(b&1) res=(res*a)%P;
		a=(a*a)%P,b>>=1;
	}
	return res;
}
int temp[N],invs[N];
struct Poly{
	int a[N],len;
	void multipleBy(const Poly &o){
		int nx=len+o.len;
		for(int i=0;i<=nx;i++) temp[i]=0;
		for(int i=0;i<=len;i++)
			for(int j=0;j<=o.len;j++)
				(temp[i+j]+=1ll*a[i]*o.a[j]%P)%=P;
		for(int i=0;i<=nx;i++) a[i]=temp[i];
		len=nx;
	}
	int& operator[](int x){
		return a[x];
	}
	void clear(){len=0,a[0]=0;}
	void clone(const Poly &o){
		len=o.len;
		for(int i=0;i<=len;i++) a[i]=o.a[i];
	}
}p[N],g[N];
vector<int> e[N];int siz[N],nxt[N],ans,Tsk,n;
void DP(int x,int fa){
	siz[x]=1;
	if(fa and e[x].size()==1){
		p[x].clear();
		p[x].len=1,p[x][1]=1;
		return;
	}
	Poly px;px.clear(),px[0]=1;int lst=0;
	p[x].clear();
	for(int v:e[x]){
		if(v==fa) continue;
		DP(v,x);
		px.multipleBy(p[v]),siz[x]+=siz[v];
		g[v].clone(px),nxt[v]=lst,lst=v;
		p[x].len=max(p[v].len+1,p[x].len);
	}
	for(int i=0;i<=p[x].len;i++) p[x][i]=0;
	px.clear(),px[0]=1;
	reverse(e[x].begin(),e[x].end());
	for(int v:e[x]){
		if(v==fa) continue;
		Poly res;res.clone(px);
		if(nxt[v]) res.multipleBy(g[nxt[v]]);
//		cerr<<"GP "<<x<<" "<<v<<" = "<<nxt[v]<<" | "<<g[nxt[v]][0]<<","<<g[nxt[v]][1]<<"\n";
		ll kp=0;
//		cerr<<"? "<<res[0]<<" "<<res[1]<<" "<<res.len<<"\n";
		for(int i=0;i<=res.len;i++){
			for(int j=1;j<=p[v].len;j++){
				ll gp=(1ll*res[i]*p[v][j]%P)*(1ll*j*invs[i+j]%P)%P;
//				cout<<gp<<"| "<<(1ll*p[v][j]*res[i]%P)<<": "<<x<<","<<i<<","<<j<<" "<<v<<"\n";
				(p[x][j+1]+=gp)%=P;kp=(kp+gp)%P;
			}
		}
		px.multipleBy(p[v]);
		ans=(ans+1ll*(1-kp)*siz[v]%P)%P;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	cerr<<"MEM "<<(sizeof(p)*3/1024/1024)<<" Megabytes\n";
	ios::sync_with_stdio(false),cin.tie(nullptr);
	int Cid;cin>>Cid;
	for(int i=1;i<=5003;i++) invs[i]=qpow(i,P-2);
	cin>>Tsk;
	while(Tsk--){
		cin>>n;ans=0;
		for(int i=1;i<=n;i++) e[i].clear(),g[i].clear(),p[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			e[u].emplace_back(v),e[v].emplace_back(u);
		}
		DP(1,0);
		cout<<(ans%P+P)%P<<"\n";
	}
}
/*
天真想法之一，我们求 px 表示该点为根往下的重链长度期望
然后求 fx 表示 x 到父亲的边被选择的可能性，这个求出 px 之后就可以计算
到底能不能用长度直接转移，我怎么知道，试试看呗
但是多半不怎么对，要不然 5000 的数据范围还是太宽松了
但是这样肯定是对的，就是记录 px,l 表示 x 往下的重链长度为 l 的概率
这个转移的时候，我们能够使用树形背包的技巧进行优化，

他就是个多项式乘多项式，做成这样我优化不了，现在写代码吧 
你要是会写 FFT 估计能过 
 
唉， 
希望省选没人做迷惑行为大赏 
*/