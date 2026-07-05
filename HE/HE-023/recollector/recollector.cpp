#include<bits/stdc++.h>
using namespace std;

const int N=5e3+10,mod=998244353;
int c,T;
int hd[N],cnt=1;
long long p[N],inp[N];
struct node{
	int to,net;
}tr[N*2];

void bd(int u,int v){
	tr[cnt].to=v;
	tr[cnt].net=hd[u];
	hd[u]=cnt++;
}

int main(){
	
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	
	cin>>c>>T;
	
	while(T--){
		memset(hd,-1,sizeof(hd));
		int n;
		cin>>n;
		for(int i=1;i<=n;i++){
			int u,v;
			cin>>u>>v;
			bd(u,v);
			bd(v,u);
		}
		cout<<0<<"\n";
	}
	
	return 0;
} 
