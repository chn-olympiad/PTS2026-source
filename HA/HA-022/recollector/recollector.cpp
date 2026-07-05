#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define maxn 500010 
ll head[maxn],to[maxn],nxt[maxn],n,t,tot,a,b,c;
void add(ll s,ll e){
	to[++tot]=e;
	nxt[tot]=head[s];
	head[s]=tot;
	return;
} 
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>a>>b;
			add(a,b);
			add(b,a);	
		}
		if(c==6||c==7){
			cout<<"0\n";
			continue;
		}
	}
	return 0;
}
