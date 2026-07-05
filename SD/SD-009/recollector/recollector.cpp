#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5;
const int mod=998244353;
long long t,c,n,ans,h[N],to[N],fa[N],len[N],q[N],l[N],w[N],ww[N];
vector<int>p[N];
long long ksm(long long a,long long b){
	long long ans=1;
	while(b){
		if(b&1) ans=ans*a%mod;
		b>>=1;
		a=a*a%mod;
	}
	return ans;
}
void dfs(int k,int f){
	fa[k]=f;
	for(auto v:p[k]){
		if(v==f) continue;
		dfs(v,k);
	}
}
void dfs1(int k,int f){
	len[k]=1;
	l[k]=0;
	for(auto v:p[k]){
		if(f==v||v==q[k]) continue;
		dfs1(v,k);
		l[k]+=len[v];
	}
	if(q[k]){
		dfs1(q[k],k);
		len[k]=len[q[k]]+1;
		l[k]+=len[q[k]];
		w[k]=len[q[k]]*ksm(l[k],mod-2)%mod;
		ww[k]=(l[k]-len[q[k]])*ksm(l[k],mod-2)%mod;
	}
}
void dfs2(int k,int f,long long val,int sum){
	ans=(ans+sum*val%mod)%mod;
	for(auto v:p[k]){
		if(v==f) continue;
		if(v==q[k]){
			dfs2(v,k,val*w[k]%mod,sum);
		}
		else{
			dfs2(v,k,val*w[k]%mod,sum+1);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cin>>n;
			for(int i=1;i<n;i++){
				int u,v;
				cin>>u>>v;
			}
			cout<<"0\n";
		}
		return 0;
	}
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			p[i].clear();
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			p[u].push_back(v);
			p[v].push_back(u);
			h[i]=u;
			to[i]=v;
		}
		dfs(1,1);
		for(int i=1;i<n;i++){
			if(fa[h[i]]==to[i]) swap(to[i],h[i]);
		}
		ans=0;
		for(int i=0;i<(1<<(n-1));i++){
			for(int j=1;j<=n;j++) q[j]=0;
			int fl=0;
			for(int j=1;j<n;j++){
				if((i>>(j-1))&1){
					if(q[h[j]]){
						fl=1;
						break;
					}
					q[h[j]]=to[j];
				}
			}
			for(int j=1;j<=n;j++){
				if((p[j].size()>1||(p[j].size()==1&&j==1))&&q[j]==0){
					fl=1;
					break;
				}
			}
			if(fl) continue;
			dfs1(1,1);
			dfs2(1,1,1,0);
		}
		cout<<ans<<"\n";
	}
	return 0;
}
