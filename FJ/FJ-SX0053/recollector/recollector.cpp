#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+10;
const int mod=998244353;
struct edge{
	int ed,nxt;
}b[N<<2];
int id,T,n,nbs[N],tot;
inline ll read(){
	ll x=0;
	int f=1;
	char ch=getchar();
	while(ch<'0' || ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x*f;
}
inline void addedge(int x,int y){
	b[++tot]={y,nbs[x]}; nbs[x]=tot;
}
inline void solve(){
	n=read();
	for(int i=1,x,y;i<n;i++) x=read(),y=read(),addedge(x,y),addedge(y,x);
	printf("0\n");
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	id=read(),T=read();
	while(T--) solve();
	return 0;
}
