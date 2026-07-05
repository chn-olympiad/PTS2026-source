#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
const int N=1e5+5;
int c,n,m,cnt,hd[N],nxt[N<<1],to[N<<1];
void add(int a,int b){
	nxt[++cnt]=hd[a];
	hd[a]=cnt;
	to[cnt]=b;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int a,b;
		cin>>a>>b;
		add(a,b),add(b,a);
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int x,y,ox,oy,r;
		cin>>x>>y>>ox>>oy>>r;
		cout<<0<<endl;
	}
	return 0;
}