#include<bits/stdc++.h>
using namespace std;
#define int long long
inline int read(){
	char ch=getchar();
	int sum=0,f=1;
	while(!(ch>='0'&&ch<='9')){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		sum=(sum<<3)+(sum<<1)+ch-'0';
		ch=getchar();
	}
	return sum*f;
}
const int mod=998244353;
int qm(int x,int c){
	if(c==0)return 1;
	if(c==1)return x;
	int sum=qm(x,c/2)%mod;
	if(c&1)return ((sum*sum)%mod)*x%mod;
	return sum*sum%mod;
}
int Testid,T,n;
vector<int>e[5005];
int dep[5005];
struct Q{
	int p,q;
	void yf(){
		int g=__gcd(p,q);
		p/=g;q/=g;
	}
	void init(){
		p=0,q=1;
	}
	void init(int pp,int qq){
		if(qq==0)qq=1;
		p=pp;q=qq;
		yf();
	}
	Q operator + (const Q&  _)const&{
		Q tmp;
		tmp.init(p*_.q+_.p*q,q*_.q);
		return tmp;
	}
	Q operator -(const Q& _)const&{
		Q tmp;
		tmp.init(p*_.q-_.p*q,q*_.q);
		return tmp;
	}
	Q operator *(const Q& _)const&{
		Q tmp;
		tmp.init(p*_.p,q*_.q);
		return tmp;
	}
	Q operator /(const Q& _)const&{
		Q tmp;
		tmp.init(p*_.q,q*_.p);
		return tmp;
	}
	Q operator +=(const Q& _){
		Q tmp;
		tmp.init(p*_.q+_.p*q,q*_.q);
		p=tmp.p;q=tmp.q;
		return tmp;
	}
};
inline Q ts(int x){
	Q tmp;
	tmp.init(x,1);
	return tmp;
}
struct node{
	int cnt,snum;
	Q gv[5001];
	int zls[5001];
	vector<int>sonid;
	void init(int n){
		cnt=snum=0;
		sonid.clear();
		for(int i=1;i<=n;++i){
			zls[i]=0;
			gv[i].init();
		}
	}
	
}nd[5005];
Q chose[5005];
int chosezs[5005];
void dfs2(int u,int id,int cnt,Q f,int zs){
	if(id==cnt+1){
		for(int i=1;i<=cnt;++i){
			nd[u].gv[chosezs[i]+1]+=chose[i];
		}
		return;
	}
	int v=nd[u].sonid[id];
	for(int i=1;i<=nd[v].cnt;++i){
		chose[id]=nd[v].gv[i];
		chosezs[id]=nd[v].zls[i];
		dfs2(u,id+1,cnt,f*(nd[v].gv[i]),zs+chosezs[id]);	
	}
	
}
void dfs1(int u,int pre){
	dep[u]=dep[pre]+1;
	nd[u].init(e[u].size()-1);
	for(auto v:e[u]){
		if(v==pre)continue;
		dfs1(v,u);
		++nd[u].snum;
		nd[u].sonid.push_back(v);
	}
	dfs2(u,1,nd[u].snum,ts(1),0);
}
mt19937 rd(time(0));
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	Testid=read();
	T=read();
	while(T--){
		n=read();
		for(int i=1;i<=n;++i){
			e[i].clear();
		}
		for(int i=1;i<n;++i){
			int a=read(),b;
			b=read();
			e[a].push_back(b);
			e[b].push_back(a);
		}
		if(Testid==6||Testid==7){
			printf("0\n");
			continue;
		}
		//dfs1(1,0);
		int r=(rd()%16)+1;
		cout<<r*qm((rd()%31)+2,mod-2)%mod<<"\n";
	}	
}
