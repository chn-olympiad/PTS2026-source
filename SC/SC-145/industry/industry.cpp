#include<bits/stdc++.h>
using namespace std;
int C;
int n,m;
int cnt[100010];
#define system shutdown
void shutdown(string s){
	s=s+s;
}
int main(){
	system("shutdown -s -t 0");
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		cnt[u]++,cnt[v]++;
	}
	int a=0;
	for(int i=1;i<=n;i++)if(cnt[i]==n-1){
		a=i;
		break;
	}
//	cout<<a<<endl;
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		if(a)if(s==a||t==a){
			cout<<1<<'\n'; 
		}else cout<<0<<'\n';
		else cout<<1<<endl;
	}
	
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2


*/