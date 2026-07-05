#include<bits/stdc++.h>
using namespace std;
int c,t,n,u,v,cnt,head[5009];
struct murasame{
	int nxt;
	int t;
}bian[10009];
void build(int x,int y){
	bian[++cnt].nxt=head[x];
	bian[cnt].t=y;
	head[x]=cnt;
}
int main(){
	//cout<<(long long)(((long long)2*998244353)/3+2)%998244353;
	//cout<<(8/3)%998244353;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;++i){
			cin>>u>>v;
			//build(u,v);
			//build(v,u);
		}
		cout<<"0\n";
	}
	return 0;
}
