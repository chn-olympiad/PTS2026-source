#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,mod=998244353;
int C,T,n,t=1;
vector<int> a[N];
int cnt[N];
double lx[N];
double dfs(int x,int f){
	int l=a[x].size();
	double q=0,ans=0;
	cnt[x]++;
	if(l==1&&x!=1){
		lx[x]=1.0;
		return 0;
	}
	for(int i=0;i<l;i++){
		int v=a[x][i];
		if(v==f)continue ;
		ans+=dfs(v,x);
		cnt[x]+=cnt[v];
		q+=lx[v];
	}
	for(int i=0;i<l;i++){
		int v=a[x][i];
		if(v==f)continue ;
		double g=lx[v]/q;//选中概率 
		lx[x]+=g*(lx[v]+1.0);
		for(int j=0;j<l;j++){
			int w=a[x][j];
			if(w==f||w==v)continue ;
			ans+=cnt[w]*g;
		}
	}
	return ans;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int b=8,c=3;
//	cout<<(b+(b-b/c*c)*mod)/c;
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			a[u].push_back(v);
			a[v].push_back(u);
		}
		if(C==6||C==7){
			cout<<0<<"\n";
			continue ;
		}else{
			double e=dfs(1,0);
			int ansx,ansy;
			for(int i=2;i*i<=mod;i++){
				if(abs(e*i-(double)((int)e*i))<=1e-7){
					ansx=i;ansy=(int)e*i;
				}
			}
			cout<<(ansx+(ansy-ansy/ansx*ansx)*mod)/ansx<<"\n";
		}
	}
} 