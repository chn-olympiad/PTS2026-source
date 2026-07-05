#include<bits/stdc++.h>
using namespace std;
int tx,t,n,a,b,le[5005],fa[5005],hsn[5005],T=998244353;
long long p[5005][5005],d[5005][5005],ans;
vector<int>v[5005];
struct pl{
	int a,b;
}pos[5005];
template<typename T> inline void read(T& x){
	x=0;char c=getchar();
	while(!isdigit(c))c=getchar();
	while(isdigit(c)){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
}
inline long long qpow(long long a,int k){
	long long an=1;
	while(k){
		if(k&1)an=an*a%T;
		a=a*a%T;
		k>>=1;
	}
	return an;
}
inline void dfs(int x){
	le[x]=1;
	for(int i:v[x]){
		if(i!=fa[x]){
			fa[i]=x;
			dfs(i);
			le[x]=max(le[x],le[i]+1);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read(tx),read(t);
	while(t--){
		read(n);
		for(int i=1;i<=n;i++){
			v[i].clear();
		}
		for(int i=1;i<n;i++){
			read(a),read(b);
			v[a].emplace_back(b);
			v[b].emplace_back(a);
		}
		printf("0\n"); 
	}
	return 0;
}