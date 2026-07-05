#include<bits/stdc++.h>
#define int long long
#define map unordered_map
using namespace std;
const int N=5e3+10,M=998244353;
vector<int>a[N],b[N],null;
void dfs1(int x,int f){
	for(auto i:b[x]){
		if(i!=f){
			a[x].push_back(i);
//			cout<<x<<" "<<i<<"\n";
			dfs1(i,x);
		}
	}
}
int ans[N];
map<int,int>s[N];
int power(int b,int i){
	int ans=1,tmp=b;
	while(i){
		if(i&1){
			ans*=tmp;
			ans%=M;
		}
		tmp*=tmp;
		tmp%=M;
		i>>=1;
	}
	return ans;
}
map<int,int>sum[N],resum[N],mnull;
void dfs(int x,int f){
	if(a[x].size()==0&&f!=0){
		s[x][1]=1;
		return;
	}
	for(int i=1;i<=a[x].size();i++){
		if(a[x][i-1]==f)continue;
		dfs(a[x][i-1],x);
	}
	for(int i=0;i<=a[x].size()+1;i++){
		sum[i]=mnull;
		resum[i]=mnull;
	}
	sum[0][0]=1;
	resum[a[x].size()+1][0]=1;
	for(int i=1;i<=a[x].size();i++){
		if(a[x][i-1]==f)continue;
		for(auto k:s[a[x][i-1]]){ 
			for(auto j:sum[i-1]){ 
				sum[i][j.first+k.first]+=k.second*j.second%M;
				sum[i][j.first+k.first]%=M;
			}
		}
	}
	for(int i=a[x].size();i>0;i--){
		if(a[x][i-1]==f)continue;
		for(auto k:s[a[x][i-1]]){ 
			for(auto j:resum[i+1]){
				resum[i][j.first+k.first]+=k.second*j.second%M;
				resum[i][j.first+k.first]%=M;
			}
		}
	}
	for(int i=1;i<=a[x].size();i++){
		if(a[x][i-1]==f)continue;
		for(auto j:s[a[x][i-1]]){
			map<int,int>sb,tmp,null;
			sb[0]=1;
			tmp=sb;
			sb=null;
			for(auto k:sum[i-1]){
				for(auto j:tmp){ 
					sb[j.first+k.first]=(sb[j.first+k.first]+j.second*k.second)%M;
				}
			}
			tmp=sb;
			sb=null;
			for(auto k:resum[i+1]){
				for(auto j:tmp){
					sb[j.first+k.first]=(sb[j.first+k.first]+j.second*k.second)%M;
				}
			}
			tmp=sb;
			sb=null;
			for(auto k:tmp){
				sb[j.first+k.first]=(sb[j.first+k.first]+k.second)%M;
			}
			tmp=null;
			for(auto k:sb){
				ans[a[x][i-1]]=(ans[a[x][i-1]]+k.second*j.second%M*j.first%M*power(k.first,M-2))%M;
			}
			s[x][j.first+1]=(s[x][j.first+1]+ans[a[x][i-1]]*j.second)%M;
		}
		ans[a[x][i-1]]=((1-ans[a[x][i-1]])%M+M)%M;
	}
}
void dfs2(int x,int f){
	ans[x]+=ans[f];
	ans[x]%=M;
	for(auto i:a[x]){
		if(i==f)continue;
		dfs2(i,x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n;
		cin>>n;
		for(int i=1;i<=n;i++){
			a[i]=null;
		}
		for(int i=1;i<=n;i++){
			b[i]=null;
		}
		int flag=1;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			b[u].push_back(v);
			b[v].push_back(u);
			flag&=(u==i&&v==i+1);
		}
		map<int,int>null;
		for(int i=1;i<=n;i++){
			s[i]=null;
		}
		memset(ans,0,sizeof ans);
		dfs1(1,0);
		dfs(1,0);
		dfs2(1,0);
		int sum=0;
		for(int i=1;i<=n;i++){
			sum=(sum+ans[i])%M;
		} 
		cout<<sum;
		cout<<'\n';
	}
	return 0;
}
