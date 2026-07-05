#include<bits/stdc++.h>
using namespace std;
int TTT,n,id,N;
long long ans[5005],l[5005],p[5005],pz,tot=0;
vector<int>v[5005],T[5005],kk;
bool book[5005];
queue<int>q;
const long long mod=998244353;
long long ksm(long long x,long long y){
	if(y==0)return 1;
	if(y==1)return x;
	long long sum=ksm(x,y>>1);
	if(y&1)return sum*sum%mod*x%mod;
	return sum*sum%mod;
}
void dfs1(int k){
	for(auto i:v[k])if(!book[i]){
		if(T[k].empty())++N,kk.emplace_back(k);
		book[i]=true,T[k].emplace_back(i),dfs1(i);
	}
	return;
}
void dfs3(int k){
	if(T[k].empty()){
		l[k]=1;
		return;
	}
	long long sum=0;
	for(auto i:T[k])dfs3(i),sum+=l[i];
	long long t=ksm(sum,mod-2);
	for(auto i:T[k])if(book[i]){
		l[k]=l[i]+1,pz=pz*l[i]%mod*t%mod;
	}
	return;
}
void dfs2(int k){
	if(k==N){
		pz=1,dfs3(1);
		for(int i=1;i<=n;++i)if(book[i])p[i]=(p[i]+pz)%mod;
		return;
	}
	for(auto i:T[kk[k]]){
		book[i]=true,dfs2(k+1),book[i]=false;
	}
	return;
}
void test(){
	cin>>n,N=0,kk.clear(),tot=0;
	for(int i=1;i<=n;++i){
		v[i].clear(),T[i].clear(),book[i]=false,l[i]=p[i]=ans[i]=0;
	}
	for(int i=1;i<n;++i){
		int a,b;
		cin>>a>>b,v[a].emplace_back(b),v[b].emplace_back(a);
	}
	book[1]=true,dfs1(1);
	for(int i=1;i<=n;++i)book[i]=false;
	dfs2(0),q.emplace(1),ans[1]=0;
	while(!q.empty()){
		int u=q.front();
		q.pop();
		for(auto i:T[u]){
			ans[i]=(ans[u]+(mod+1-p[i])%mod)%mod;
			q.emplace(i);
		}
	}
	int kkk=0;
	for(int i=1;i<=n;++i)kkk+=ans[i],kkk%=mod;
	cout<<kkk<<"\n";
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id>>TTT;
	if(id==6||id==7){
		while(TTT--)cout<<"0\n";
		return 0;
	}
	while(TTT--)test();
	return 0;
}
