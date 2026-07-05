#include<bits/stdc++.h>
using namespace std;
const long long p=998244353;
inline long long qpow(long long x,long long y){
	long long rtr=1;
	for(;y;y>>=1){
		if(y&1)
		rtr=rtr*x%p;
		x=x*x%p;
	}
	return rtr;
}
struct node{
	int end,nxt;
}edge[10100];
int cs,cases,n,ecnt,head[5100];
long long t[5100],invt[5100],inv[5100],size[5100],maxl[5100],dp1[3][5100],dp2[5010][5010],dp[3][5100],f[5100][5100],g[5100],ans;
inline void add(int x,int y){
	++ecnt;
	edge[ecnt]=node{y,head[x]};
	head[x]=ecnt;
}
vector<int> v;
void dfs(int x,int y,int z){
	// cout<<"dfs"<<x<<" "<<y<<"  "<<z<<endl;
	ans+=z;
	size[x]=1;
	maxl[x]=1;
	bool bb=1;
	for(int i=head[x];i;i=edge[i].nxt){
		if(edge[i].end^y){
			bb=0;
			dfs(edge[i].end,x,z+1);
			maxl[x]=max(maxl[x],maxl[edge[i].end]+1);
		}
	}
	if(bb){
		f[x][1]=1;
		return;
	}
	memset(dp,0,sizeof(dp));
	memset(dp1,0,sizeof(dp1));
	dp1[0][0]=1;
	v.clear();
	for(int i=head[x];i;i=edge[i].nxt){
		if(edge[i].end^y){
			// cout<<x<<"->"<<edge[i].end<<endl;
			v.emplace_back(edge[i].end);
			for(int j=0;j<=size[x];++j){
				for(int k=0;k<=size[edge[i].end];++k){
					dp[0][j+k]=(dp[0][j+k]+dp1[0][j]*f[edge[i].end][k])%p;
					// dp[1][j+k]=(dp[1][j+k]+dp1[0][j]*f[edge[i].end][k]%p*k+dp1[1][j]*f[edge[i].end][k])%p;
					dp[1][j+k]=(dp[1][j+k]+dp1[0][j]*f[edge[i].end][k]%p*size[edge[i].end]%p*k+dp1[1][j]*f[edge[i].end][k])%p;
					// cout<<j<<" "<<k<<"  "<<dp1[0][j]*f[edge[i].end][k]%p<<endl;
				}
			}
			size[x]+=size[edge[i].end];
			for(auto k:{0,1}){
				for(int j=0;j<=size[x];++j){
					dp1[k][j]=dp[k][j];
					dp[k][j]=0;
				}
			}
			// for(int j=1;j<=size[x];++j){
			// 	cout<<dp1[0][j]<<" ";
			// }
			// cout<<endl;
			// for(int j=1;j<=size[x];++j){
			// 	cout<<dp1[1][j]<<" ";
			// }
			// cout<<endl;
			g[x]+=g[edge[i].end];
		}
	}
	for(int i=1;i<=size[x];++i){
		g[x]=(g[x]+dp1[1][i]*inv[i])%p;
	}
	// cout<<"g["<<x<<"]="<<g[x]<<endl;
	sort(v.begin(),v.end(),[](int x,int y){return maxl[x]>maxl[y];});
	int tsz=v.size();
	dp2[0][0]=1;
	int sum=0;
	// memset(dp2,0,sizeof(dp2));
	for(int i=0;i<tsz-1;++i){
		for(int j=0;j<=sum+maxl[v[i]];++j){
			dp2[i+1][j]=0;
		}
		for(int k=0;k<=sum;++k){
			for(int j=1;j<=maxl[v[i]];++j){
				dp2[i+1][k+j]=(dp2[i+1][k+j]+dp2[i][k]*f[v[i]][j])%p;
			}
		}
		// cout<<"pre"<<x<<" "<<v[i]<<endl;
		sum+=maxl[v[i]];
		// for(int j=0;j<=sum;++j){
		// 	cout<<dp2[i+1][j]<<" ";
		// }
		// cout<<endl;
	}
	memset(dp1[0],0,sizeof(dp1[0]));
	dp1[0][0]=1;
	int ts=0;
	for(int i=tsz-1;~i;--i){
		memset(dp[0],0,sizeof(dp[0]));
		for(int j=0;j<=sum;++j){
			for(int k=0;k<=ts;++k){
				dp[0][j+k]=(dp[0][j+k]+dp2[i][j]*dp1[0][k])%p;
			}
		}
		// cout<<"cur"<<x<<" "<<v[i]<<endl;
		// for(int j=0;j<=n;++j){
		// 	cout<<dp[0][j]<<" ";
		// }
		// cout<<endl;
		for(int j=0;j<=maxl[v[i]];++j){
			for(int k=0;k<=sum+ts;++k){
				f[x][j+1]=(f[x][j+1]+f[v[i]][j]*dp[0][k]%p*inv[j+k])%p;
				// cout<<"gef"<<j<<" "<<k<<"  "<<f[v[i]][j]<<" "<<dp[0][k]<<"  "<<f[x][j+1]<<endl;
			}
		}
		if(i){
			for(int j=0;j<=ts+maxl[v[i]];++j){
				dp1[1][j]=0;
			}
			for(int k=0;k<=ts;++k){
				for(int j=1;j<=maxl[v[i]];++j){
					dp1[1][j+k]=(dp1[1][j+k]+dp1[0][k]*f[v[i]][j])%p;
				}
			}
			ts+=maxl[v[i]];
			for(int j=0;j<=ts;++j){
				dp1[0][j]=dp1[1][j];
			}
			sum-=maxl[v[i-1]];
			// cout<<"bpre"<<x<<" "<<v[i]<<endl;
			// for(int j=0;j<=ts;++j){
			// 	cout<<dp1[0][j]<<" ";
			// }
			// cout<<endl;
		}
	}
	for(int i=1;i<=size[x];++i){
		f[x][i]=f[x][i]*(i-1)%p;
	}
	// cout<<"get f"<<x<<endl;
	// for(int i=0;i<=size[x];++i){
	// 	cout<<f[x][i]<<" ";
	// }
	// cout<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	t[0]=1;
	for(int i=1;i<5008;++i){
		t[i]=t[i-1]*i%p;
	}
	invt[5007]=qpow(t[5007],p-2);
	for(int i=5006;i;--i){
		invt[i]=invt[i+1]*(i+1)%p;
	}
	invt[0]=1;
	for(int i=1;i<5008;++i){
		inv[i]=invt[i]*t[i-1]%p;
		// assert(inv[i]*i%p==1);
	}
	// cout<<(inv[16]+inv[18])%p<<endl;
	scanf("%d%d",&cs,&cases);
	for(;cases;--cases){
		ans=0;
		ecnt=0;
		memset(head,0,sizeof(head));
		memset(f,0,sizeof(f));
		memset(g,0,sizeof(g));
		scanf("%d",&n);
		int ta,tb;
		for(int i=1;i<n;++i){
			scanf("%d%d",&ta,&tb);
			add(ta,tb);
			add(tb,ta);
		}
		dfs(1,0,0);
		ans=(ans-g[1])%p;
		if(ans<0)
		ans+=p;
		printf("%lld\n",ans);
	}
	return 0;
}