#include<bits/stdc++.h>
using namespace std;
vector<int> a[5044];
int c,t;
int z,x,n;
const int p=998244353;
int fa[5044],f[5044],sl[5044];
int ans1[5044],ans2;
int s[5044][5044],d[5044];
void dfs(int q,int w){
	int len=a[q].size();
	fa[q]=w;f[q]=1;
	for(int i=0;i<len;i++){
		int e=a[q][i];
		if(e!=w){
			dfs(e,q);
			f[q]=max(f[q],f[e]+1);
		}
	}
	return;
}
void dfs2(int q,int w){
	int len=a[q].size();
	sl[q]=1;
	for(int i=0;i<len;i++){
		int e=a[q][i];
		if(e!=w){
			dfs2(e,q);
			sl[q]+=sl[e];
		}
	}
	ans2=(ans2+(sl[q])*1ll*ans1[q])%p;
	return;
}
long long qsm(long long q,long long w){
	long long e=1;
	while(w){
		if(w&1)e=e*q%p;
		q=q*q%p;
		w>>=1;
	}
	return e;
}
void dfs1(int q,int w){
	int len=a[q].size(),res=0;
	for(int i=0;i<len;i++){
		int e=a[q][i];
		if(e!=w){
			dfs1(e,q);
			res=(res+d[e])%p;
		}
	}
	if(len==1&&w!=0){
		s[q][1]=1;d[q]=1;
		return;
	}
	for(int i=0;i<len;i++){
		int e=a[q][i];
		if(e!=w){
			//cout<<e<<" "<<d[e]<<" "<<res<<"\n";
			ans1[e]=0;
			for(int j=1;j<=f[e];j++){
				if(s[e][j]==0)continue;
				res=(res-d[e]+j+p)%p;
				s[q][j+1]+=s[e][j]*((j*1ll*qsm(res,p-2))%p)%p;
				ans1[e]+=(j*1ll*qsm(res,p-2))%p;
				ans1[e]%=p;
				s[q][j+1]%=p;
				res=(res+d[e]-j)%p;
			}
			ans1[e]=(1-ans1[e]+p)%p;
		}
	}
	d[q]=0;
	for(int j=1;j<=f[q];j++){
		d[q]=(d[q]+s[q][j]*1ll*j%p)%p;
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		memset(s,0,sizeof s);
		cin>>n;
		for(int i=2;i<=n;i++){
			cin>>z>>x;
			a[z].push_back(x);
			a[x].push_back(z);
		}
		dfs(1,0);
		dfs1(1,0);
		ans2=0;
		dfs2(1,0);
		//for(int i=1;i<=n;i++){
		//	cout<<ans1[i]<<" ";
		//}
		//cout<<"\n";
		cout<<ans2<<"\n";
		for(int i=1;i<=n;i++){
			a[i].clear();
		}
	}
	return 0;
}
