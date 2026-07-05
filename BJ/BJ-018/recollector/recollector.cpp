#include<bits/stdc++.h>
using namespace std;

const int N=5e3,mod=998244353;

long long inv[N+5];

void init_inv(){
	inv[1]=1;
	for(int i=2;i<=N;++i){
		inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	}
	return;
}

int tid,t;
int n;
int ux[N+5],vx[N+5];
vector<int> mp[N+5],mp2[N+5];
int dep[N+5],sz[N+5];

void dfs1(int x,int fx){
	dep[x]=dep[fx]+1;
	sz[x]=1;
	for(int i=0;i<mp[x].size();++i){
		if(mp[x][i]==fx){
			continue;
		}
		mp2[x].push_back(mp[x][i]);
		dfs1(mp[x][i],x);
		sz[x]+=sz[mp[x][i]];
	}
	return;
}

int f[N+5][N+5],lf[N+5],lfi[N+5];
int bp[3][N+5],len_bp;
int bp2[N+5][N+5];
int tbp[N+5];
int seq[N+5],ln;
int E[N+5];
int tmp[3][N+5];
int tmp2[N+5][N+5];
long long ans;

bool cmp(int x,int y){
	return lf[x]<lf[y];
}

void do_bp0(int u){
	sort(seq+1,seq+ln+1,cmp);
	bp[0][0]=1;
	len_bp=0;
	for(int i=1;i<=ln;++i){
		int x=seq[i];
		for(int j1=0;j1<=len_bp;++j1){
			for(int j2=0;j2<=lf[x];++j2){
				tmp[0][j1+j2]=(tmp[0][j1+j2]+1ll*bp[0][j1]*f[x][j2])%mod;
				tmp[1][j1+j2]=(tmp[1][j1+j2]+1ll*bp[1][j1]*f[x][j2])%mod;
				tmp[1][j1+j2]=(tmp[1][j1+j2]+1ll*bp[0][j1]*f[x][j2]%mod*j2%mod*sz[x])%mod;
			}
		}
		len_bp+=lf[x];
		for(int j=0;j<=len_bp;++j){
			bp[0][j]=tmp[0][j];
			bp[1][j]=tmp[1][j];
			tmp[0][j]=0;
			tmp[1][j]=0;
		}
	}
	for(int i=0;i<=len_bp;++i){
		ans=(ans+1ll*bp[1][i]*inv[i])%mod;
	}
	return;
}

void do_bp1(int u){
	sort(seq+1,seq+ln+1,cmp);
	bp[0][0]=1;
	len_bp=0;
	int mi=n;
	for(int i=1;i<=ln;++i){
		int x=seq[i],lmk=lf[seq[i-1]];
		mi=min(mi,lfi[seq[i-1]]);
		for(int j1=0;j1<=len_bp;++j1){
			for(int j2=lfi[x];j2<=lf[x];++j2){
				tmp[0][j1+j2]=(tmp[0][j1+j2]+1ll*bp[0][j1]*f[x][j2])%mod;
				if(i!=ln){
					tmp2[j2][j1+j2]=(tmp2[j2][j1+j2]+1ll*bp[0][j1]*f[x][j2]%mod*j2)%mod;
				}
				else{
					f[u][j2]=(f[u][j2]+1ll*bp[0][j1]*f[x][j2]%mod*j2%mod*inv[j1+j2])%mod;
				}
				for(int k=mi;k<=lmk;++k){
					tmp2[k][j1+j2]=(tmp2[k][j1+j2]+1ll*bp2[k][j1]*f[x][j2])%mod;
				}
			}
		}
		len_bp+=lf[x];
		if(i!=ln){
			lmk=lf[x];
		}
		for(int j=0;j<=len_bp;++j){
			bp[0][j]=tmp[0][j];
			tmp[0][j]=0;
			for(int k=mi;k<=lmk;++k){
				bp2[k][j]=tmp2[k][j];
				tmp2[k][j]=0;
			}
		}
	}
	for(int i=0;i<=len_bp;++i){
		for(int j=0;j<=lf[seq[ln-1]];++j){
			f[u][j]=(f[u][j]+1ll*bp2[j][i]*inv[i])%mod;
			bp2[j][i]=0;
		}
	}
	return;
}

int pr[N+5][N+5],lpr[N+5];
int sf[N+5][N+5],lsf[N+5];
int tmpx[N+5],len_tmp;

void do_bp2(int u){
	for(int i=0;i<=ln+1;++i){
		lpr[i]=0;
		lsf[i]=0;
		for(int j=0;j<=n;++j){
			pr[i][j]=0;
			sf[i][j]=0;
		}
	}
	pr[0][0]=1;
	sf[ln+1][0]=1;
	for(int i=1;i<=ln;++i){
		int x=seq[i];
		for(int j1=0;j1<=lpr[i-1];++j1){
			for(int j2=lfi[x];j2<=lf[x];++j2){
				pr[i][j1+j2]=(pr[i][j1+j2]+1ll*pr[i-1][j1]*f[x][j2])%mod;
			}
		}
		lpr[i]=lpr[i-1]+lf[x];
	}
	for(int i=ln;i>=1;--i){
		int x=seq[i];
		for(int j1=0;j1<=lsf[i+1];++j1){
			for(int j2=lfi[x];j2<=lf[x];++j2){
				sf[i][j1+j2]=(sf[i][j1+j2]+1ll*sf[i+1][j1]*f[x][j2])%mod;
			}
		}
		lsf[i]=lsf[i+1]+lf[x];
	}
	for(int i=1;i<=ln;++i){
		int x=seq[i];
		len_tmp=lpr[i-1]+lsf[i+1];
		for(int jp=0;jp<=lpr[i-1];++jp){
			for(int js=0;js<=lsf[i+1];++js){
				tmpx[jp+js]=(tmpx[jp+js]+1ll*pr[i-1][jp]*sf[i+1][js])%mod;
			}
		}
		for(int j=0;j<=len_tmp;++j){
			for(int jx=lfi[x];jx<=lf[x];++jx){
				long long P=1ll*tmpx[j]*f[x][jx]%mod;
				f[u][jx]=(f[u][jx]+P*jx%mod*inv[j+jx])%mod;
			}
		}
		for(int j=0;j<=len_tmp;++j){
			tmpx[j]=0;
		}
	}
	return;
}

void dfs2(int x,int fx){
	if(mp2[x].size()==0){
		f[x][1]=1;
		lf[x]=1;
		lfi[x]=1;
		return;
	}
	lf[x]=1;
	lfi[x]=n;
	for(int i=0;i<mp2[x].size();++i){
		dfs2(mp2[x][i],x);
		lf[x]=max(lf[x],lf[mp2[x][i]]+1);
		lfi[x]=min(lfi[x],lfi[mp2[x][i]]+1);
	}
	ln=mp2[x].size();
	for(int i=0;i<mp2[x].size();++i){
		seq[i+1]=mp2[x][i];
	}
	do_bp0(x);
	if(lf[x]<=100){
		do_bp1(x);
	}
	else if(ln<=300){
		do_bp2(x);
	}
	else{
		do_bp1(x);
	}
	for(int i=lf[x];i>=1;--i){
		swap(f[x][i],f[x][i-1]);
	}
	return;
}

long long solve(){
	long long cnt=0;
	for(int i=1;i<=n;++i){
		E[i]=0;
		for(int j=0;j<=n;++j){
			f[i][j]=0;
		}
	}
	dep[0]=-1;
	ans=0;
	dfs1(1,0);
	dfs2(1,0);
	for(int i=1;i<=n;++i){
		cnt=(cnt+dep[i])%mod;
	}
	return (cnt-ans+mod)%mod;
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	init_inv();
	cin>>tid>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;++i){
			cin>>ux[i]>>vx[i];
			mp[ux[i]].push_back(vx[i]);
			mp[vx[i]].push_back(ux[i]);
		}
		cout<<solve()<<'\n';
		for(int i=1;i<=n;++i){
			mp[i].clear();
			mp2[i].clear();
		}
	}
	return 0;
}//answer [48,100] pts
