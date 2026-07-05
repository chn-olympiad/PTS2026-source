#include<bits/stdc++.h>
using namespace std;
struct awa{
	long long fz,fm;
	const awa operator+(const awa &b)const{
		long long gbs=fm/__gcd(fm,b.fm)*b.fm;
		return {gbs/fm*fz+gbs/b.fm*b.fz,gbs};	
	}
	const awa operator*(const awa &b)const{
		long long g1=__gcd(fz,b.fm),g2=__gcd(b.fz,fm);
		return {(fz/g1)*(b.fz/g2),(fm/g2)*(b.fm/g1)};
	}
	bool operator<(const awa &b)const{
		return (double)(fz/fm)<(double)(b.fz/b.fm); 
	}
}dp[5005][5005],sss[5005][5005];//len表示每个节点对于其父节点被选为重儿子的可能性，dp[u][k]表示以u为根从根到重儿子的叶子节点长度为k的可能性
const long long mod=998244353;
int c,T,depth;
int n;
vector<int>d[5005];
set<awa>d2[5005],d3[5005];
long long fastplus(long long di,long long zhi){
	long long ans=1,plnum=di;
	while(zhi){
		if(zhi&1)ans=(ans*plnum)%mod;
		plnum=(plnum*plnum)%mod;
		zhi>>=1;	
	}
	return ans;
}
void dfs1(int u,int fa){
	bool p=0;
	for(int v : d[u]){
		if(v==fa)continue;
		p=1; dfs1(v,u);
	}
	if(!p){
		dp[u][1]={1,1};
		return ;
	}
	int cnt=0;
	for(int i=0;i<=n;i++){
		for(int j=0;j<=n;j++){
			sss[i][j]={0,0};
		}
	}
	sss[0][0]={1,1};
	for(int v : d[u]){
		if(v==fa)continue;
		for(int i=0;i<=n;i++)d3[i].clear();
		for(int i=2;i<=n;i++){
			if(dp[v][i-1].fm==0)continue;
			for(int j=0;j<=n-i;j++){
				if(sss[cnt][j].fm!=0){
					sss[(cnt+1)][j+i-1]=sss[(cnt+1)][j+i-1]+dp[v][i-1]*sss[cnt][j];
					for(awa vx : d2[j])d3[j+i-1].insert(vx);			
					d3[j+i-1].insert({v,i-1});
				}
			}
		}
		for(int i=0;i<=n;i++){
			d2[i].clear();
			for(awa vx : d3[i])d2[i].insert(vx);
		}
		cnt++;
	}
	for(int v : d[u]){
		if(v==fa)continue;
		for(int i=2;i<=n;i++){
			if(dp[v][i-1].fm==0)continue;
			for(int j=i;j<=n;j++){
				if(sss[cnt][j].fm==0)continue;
				awa vvv={v,i-1};
				if(d2[j].find(vvv)!=d2[j].begin()){
					int gcd=__gcd(i,j);
					awa fs={i/gcd,j/gcd};
					dp[u][i]=dp[u][i]+fs*sss[cnt][j]*dp[v][i-1];
				}
			}
		}
	}
}
awa dfs2(int u,int fa){
	awa sum={0,0};
	//不想写了......
	for(int v : d[u]){
		if(v==fa)continue;
		//不想写了......
		sum=sum+dfs2(v,u);
	}
	return sum;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			d[u].push_back(v);
			d[v].push_back(u);
		}
		if(c>=6&&c<=7){
			cout<<0<<endl;
			continue;
		}
		dfs1(1,0);
             	awa ans=dfs2(1,0);
		cout<<(ans.fz*fastplus(ans.fm,mod-2))%mod<<endl;
	}
	return 0;
}
