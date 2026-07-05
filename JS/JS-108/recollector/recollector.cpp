#include<bits/stdc++.h>
using namespace std;
const int P=998244353;
int cs,T,n,x,y,key,ok;
vector<int> v[5009],num[5009],kkk,vec;
int o[5009][5009],cho[5009],ans;
bool vis[5009][5009];
int read(){
	int x=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x;
}
int fast_pow(int x,int y){
	int res=1;
	while(y){
		if(y&1)res=1ll*res*x%P;
		x=1ll*x*x%P;y>>=1;
	}
	return res;
}
void Dfs(int pos){
	if(pos==kkk.size()){
		int res=1,i,all=0;
		for(i=0;i<kkk.size();i++)
			res=1ll*res*o[kkk[i]][vec[i]]%P,all+=vec[i]+1;
		for(i=0;i<kkk.size();i++){
			cho[kkk[i]]=(1ll*cho[kkk[i]]+1ll*res*(vec[i]+1)%P*fast_pow(all,P-2)%P)%P;
			o[key][vec[i]+1]=(1ll*o[key][vec[i]+1]+1ll*res*(vec[i]+1)%P*fast_pow(all,P-2)%P)%P;
			if(!vis[key][vec[i]+1])vis[key][vec[i]+1]=1,num[key].push_back(vec[i]+1);
		}
		return;
	}
	for(auto i:num[kkk[pos]]){
		vec.push_back(i);
		Dfs(pos+1);
		vec.pop_back();
	}
}
void shu(int x,int f){
	for(auto i:v[x])if(i!=f)shu(i,x);
	kkk.clear();
	for(auto i:v[x])if(i!=f)
		kkk.push_back(i);
	if(kkk.size()>0)key=x,Dfs(0);
	else o[x][0]=1,num[x].push_back(0);
}
void dfs(int x,int f){
	if(x==key){ok=1;return;}
	for(auto i:v[x])if(i!=f){
		dfs(i,x);
		if(ok){
			ans=(1ll*(ans+1-cho[i])%P+P)%P;
			return;
		}
	}
}
main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cs=read(),T=read();
	while(T--){
		n=read();ans=0;
		memset(vis,0,sizeof vis);
		for(int i=1;i<=n;i++){
			for(auto j:num[i])o[i][j]=0;
			cho[i]=0;v[i].clear(),num[i].clear();
		}
		for(int i=1;i<n;i++)x=read(),y=read(),v[x].push_back(y),v[y].push_back(x);
		shu(1,0);
		for(key=1;key<=n;key++){
			ok=0;dfs(1,0);
		}
		printf("%d\n",ans);
	}
}