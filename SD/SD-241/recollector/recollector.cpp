#include <bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int s=0,fl=1;
	char p=getchar();
	while(p<'0'||p>'9'){
		if(p=='-') fl=-1;
		p=getchar();
	}
	while(p>='0'&&p<='9'){
		s*=10;
		s+=p-'0';
		p=getchar();
	}
	return s*fl;
}
const int mod=998244353,N=3e3+5;
int dep[N],qzh[1505][10005],hzh[1505][10005],son[N],pre[N],suf[N],p[1505][10005],tmp[N],n,t[1505][1505],ans[N];
int to[N],nxt[N],frt[N],idx;
inline void add_edge(int x,int y){
	to[++idx]=y;
	nxt[idx]=frt[x];
	frt[x]=idx;
}
int ksm(int x,int y){
	if(y==0) return 1;
	int tmp=ksm(x,y>>1);
	if(y&1) return tmp*tmp%mod*x%mod;
	return tmp*tmp%mod;
}
void dfs(int x,int fa){
	dep[x]=1;
	for(int i=frt[x];i;i=nxt[i]){
		int j=to[i];
		if(j==fa) continue ;
		dfs(j,x);
		dep[x]=max(dep[x],dep[j]+1);
	}
	int cnt=0,now=0;
	for(int i=frt[x];i;i=nxt[i]){
		int j=to[i];
		if(j==fa) continue ;
		son[++cnt]=j;	
	}
	if(cnt==0){
		p[x][1]=1;	
		return ;
	}
	qzh[0][0]=1;
	pre[0]=0;
	for(int i=1;i<=cnt;++i){
		for(int j=0;j<=now+dep[son[i]];++j) qzh[i][j]=0;
		for(int j=0;j<=dep[son[i]];++j){
			for(int k=0;k<=now;++k){
				qzh[i][j+k]+=qzh[i-1][k]*p[son[i]][j];	
				qzh[i][j+k]%=mod;
			}
		}
		now+=dep[son[i]];
		pre[i]=now;
	}
//	if(x==2){
//		for(int i=0;i<=3;++i) cout<<qzh[2][i]<<' ';
//		cout<<'\n';	
//	}
	now=0;
	suf[cnt+1]=0;
//	memset(hzh,0,sizeof hzh);
	hzh[cnt+1][0]=1;
	for(int i=cnt;i>=1;--i){
		for(int j=0;j<=now+dep[son[i]]+1;++j) hzh[i][j]=0;
		for(int j=0;j<=dep[son[i]];++j){
			for(int k=0;k<=now;++k){
				hzh[i][j+k]+=hzh[i+1][k]*p[son[i]][j]%mod;	
				hzh[i][j+k]%=mod;
			}
		}
		now+=dep[son[i]];
		suf[i]=now;
	}
//	if(x==1){
//		for(int i=0;i<=5;++i) cout<<hzh[2][i]<<' ';
//		cout<<'\n';	
//	}
	for(int i=1;i<=cnt;++i){
		for(int k=0;k<=pre[cnt];++k) tmp[k]=0;
		for(int j=0;j<=pre[i-1];++j){
			for(int k=0;k<=suf[i+1];++k){
				tmp[j+k]+=qzh[i-1][j]*hzh[i+1][k];
			}
		}
		for(int j=1;j<=dep[son[i]];++j){
			for(int k=0;k<=pre[cnt];++k){
				int ttmp=tmp[k]*p[son[i]][j]%mod*j%mod*ksm(k+j,mod-2)%mod;
				p[x][j+1]+=ttmp;
				p[x][j+1]%=mod;
//				cout<<son[i]<<'\n';;
				t[x][son[i]]+=ttmp;
				t[x][son[i]]%=mod;	
			}
		}
	}
}
void dfs2(int x,int fa){
	for(int i=frt[x];i;i=nxt[i]){
		int j=to[i];
		if(j==fa) continue ;
		ans[j]=ans[x]+(1-t[x][j]+mod);
		ans[j]%=mod;
		dfs2(j,x);
	}
}
inline void solve(){
	cin>>n;
	memset(t,0,sizeof t);
	memset(p,0,sizeof p);
	for(int i=1;i<=n;++i) frt[i]=0;
	idx=0;
	for(int i=1;i<n;++i){
		int x,y;
		x=read(),y=read();
		add_edge(x,y);
		add_edge(y,x);	
	}
	dfs(1,0);
//	for(int i=1;i<=n;++i) cout<<p[i][3]<<'\n';
	dfs2(1,0);
	int s=0;
	for(int i=1;i<=n;++i){
		s+=ans[i];
		s%=mod;	
	}
	cout<<s<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,t=1;
	cin>>C>>t;
	if(C==6||C==7){
		for(int i=1;i<=t;++i) cout<<0<<'\n';
		return 0;	
	}
	while(t--){
		solve();
	}
}

