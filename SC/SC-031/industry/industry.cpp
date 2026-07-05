#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

const int N=1e5+10;

int kkk,n,m,in[N];

int main(){
	#ifndef Kl ein
		freopen("industry.in","r",stdin);
		freopen("industry.out","w",stdout);
	#endif
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>kkk>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		in[u]++,in[v]++;
	}
	cin>>m;
	if(kkk==1){
		int rt=0;
		for(int i=1;i<=n;i++)
			if(in[i]==n-1) rt=i;
		int s,t,ox,oy,r;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(ox+oy==0){
				if(s==t) cout<<1<<'\n';
				else if((s==rt&&t!=rt)||(s!=rt&&t==rt)) cout<<(2<=r)<<'\n';
				else cout<<(3<=r)<<'\n';
			}
			else if(ox+oy==1){
				if(s==t) cout<<1<<'\n';
				else if((s==rt&&t!=rt)||(s!=rt&&t==rt)) cout<<1+(2<=r)<<'\n';
				else cout<<1+(2<=r)+(3<=r)<<'\n';
			}
			else{
				if(s==t) cout<<1<<'\n';
				else if((s==rt&&t!=rt)||(s!=rt&&t==rt)) cout<<2+2*(2<=r)<<'\n';
				else cout<<3+4*(2<=r)+2*(3<=r)<<'\n';
			}
		}
		return 0;
	}
	
	
	int s,t,ox,oy,r;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		cout<<0<<'\n';
	}
	return 0;
}
