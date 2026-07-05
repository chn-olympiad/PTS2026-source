#include<bits/stdc++.h>

using namespace std;

#define LL long long
#define PLL pair<LL,LL>

const int N=5e3+5;
const LL mod=998244353;

LL c,T,n,m,k,idx,cnt,ans;
LL A[N],B[N],t[N],ty[N],fa[N],f[N][2],C[N][N];

vector<LL> E[N],sn[N],pl[N];

void clear(LL x){
	for(int i=0;i<=x;i++){
		for(int j=0;j<=x;j++){
			C[i][j]=0;
		}
	}
	for(int i=1;i<=x;i++){
		E[i].clear();sn[i].clear();pl[i].clear();
		A[i]=B[i]=t[i]=ty[i]=fa[i]=0;
	}
	return ;
}

LL fpow(LL x,LL y){
	LL pas=1,bas=x;
	while(y){
		if(y&1){
			pas=pas*bas%mod;
		}
		bas=bas*bas%mod;
		y>>=1;
	}
	return pas;
}

LL NY(LL x){
	return fpow(x,mod-2);
}

void mk(LL x){
	for(auto v:E[x]){
		if(fa[x]!=v){
			sn[x].push_back(v);
			fa[v]=x;
			mk(v);
		}
	}
	return ;
}

void check(LL x,LL y){
	LL z=1,sp=0;
	//cout<<y<<'\n';
	for(int i=1;i<=x;i++){
		//cout<<f[i][0]<<' '<<f[i][1]<<'\n';
		z=(z*f[i][1])%mod;sp+=f[i][0];
	}
	//cout<<y<<' '<<sp<<'\n';
	sp%=mod;sp=NY(sp);
	for(int i=1;i<=x;i++){
		C[y][f[i][0]+1]+=((((f[i][0]*sp)%mod)*z)%mod);
		C[y][f[i][0]+1]%=mod;
		//cout<<f[i][0]+1<<' '<<f[i][0]<<' '<<C[y][f[i][0]+1]<<' '<<sp<<'\n';
	}
	return ;
}

void dfs(LL x,LL z){
	if(z>(LL)sn[x].size()){
		check(z-1,x);return ;
	}
	LL op=sn[x][z-1],po=pl[op].size();
	for(int i=0;i<po;i++){
		f[z][0]=pl[op][i];
		//cout<<x<<' '<<op<<' '<<pl[op][i]<<' '<<C[op][pl[op][i]]<<'\n';
		f[z][1]=C[op][pl[op][i]];
		dfs(x,z+1);
	}
	return ;
}

void pf(LL x){
	if(sn[x].size()==0){
		A[x]=1;C[x][1]=1;pl[x].push_back(1);return ;
	}
	for(auto v:sn[x]){
		pf(v);
	}
	for(auto v:sn[x]){
		t[x]+=A[v];
	}
	ty[x]=NY(t[x]);
	dfs(x,1);
	A[x]=0;
	for(int i=0;i<=n;i++){
		if(C[x][i]==0)continue;
		//cout<<C[x][i]<<'\n';
		A[x]+=((i*C[x][i])%mod);
		pl[x].push_back(i);
	}
	//cout<<'\n'<<x<<' '<<A[x]<<'\n';
	return ;
}

void kw(LL x){
	if(x==1){
		B[x]=0;
		for(auto v:sn[x]){
			kw(v);
		}
		return ;
	}
	B[x]=B[fa[x]]+1;
	LL y=(A[x]*ty[fa[x]])%mod;
	B[x]=(B[x]-y+mod)%mod;
	for(auto v:sn[x]){
		kw(v);
	}
	return ;
}

LL fr(LL x,LL y){
	return (x*NY(y))%mod;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		clear(n);
		LL x=0,y=0;ans=0;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			if(y==x+1&&i==x)ans++;
			E[x].push_back(y);
			E[y].push_back(x);
		}
		if(ans==n-1){
			cout<<"0\n";
			continue;
		}
		fa[1]=1;
		mk(1);
		pf(1);
		kw(1);
		ans=0;
		for(int i=1;i<=n;i++){
			//cout<<A[i]<<' '<<B[i]<<'\n';
			ans+=B[i];
		}
		ans%=mod;
		cout<<ans<<'\n';
	}
	//cout<<fr(33,10)<<' '<<fr(3,10);
	return 0;
}
