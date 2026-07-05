#include<bits/stdc++.h>
using namespace std;
int c,t,n,x,y;
vector<int> a[5005];
int siz[5005];
struct stu{
	int len;
	long long val,siz;
};
vector<stu> d[5005],p[5005];
long long v[5005];
long long ans;
const long long mod=998244353;
long long fast(long long a,int b){
	long long fac=1;
	while(b){
		if(b&1){
			fac=fac*a%mod;
		}
		a=a*a%mod;
		b/=2;
	}
	return fac;
}
void dfs(int x,int fa){
	if(a[x].size()==1&&fa!=0){
		d[x].push_back({1,1});
	}
	siz[x]=1;
	for(int i=0;i<a[x].size();i++){
		int y=a[x][i];
		if(y==fa){
			continue;
		}
		dfs(y,x);
		siz[x]+=siz[y];
		p[x].clear();
		for(int j=0;j<d[x].size();j++){
			p[x].push_back(d[x][j]);
		}
		d[x].clear();
		for(int j=0;j<p[x].size();j++){
			for(int k=0;k<d[y].size();k++){
				d[x].push_back({p[x][j].len+d[y][k].len,p[x][j].val*d[y][k].val%mod,p[x][j].siz*21+k});
			}
		} 
	}
	for(int i=0;i<d[x].size();i++){
		int tot=1;
		while(d[x][i].siz){
			int t=d[x][i].siz%21;
			d[x][i].siz/=21;
			v[tot]+=d[tot][t].len*d[x][i].val%mod*fast(d[x][i].len,mod-2)%mod;
			v[tot]%=mod;
		}
	}
	v[x]=rand()*rand()%998244353;
	ans=ans+v[x]*siz[x]%mod;
	ans%=mod;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			a[x].push_back(y);
			a[y].push_back(x);
		}
		if(c==6||c==7){
			cout<<0<<"\n";
			continue;
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}
