#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int Cid;
int n,m,rt;vector<int> e[N];
int ff(int x,int y){
	if(x==rt){
		if(y==rt) return 1;
		return 2;
	}else{
		if(x==y) return 1;
		if(y==rt) return 2;
		return 3;
	}
}
vector<int> fpath(int x,int y){
	if(x==y) return vector<int>{x};
	if(x==rt){
		if(y==rt) return vector<int>{rt};
		else return vector<int>{rt,y}; 
	}else{
		if(y==rt) return vector<int>{rt,x};
		else return vector<int>{rt,x,y};
	}
}
void flower(){
	int rt=0;
	for(int i=1;i<=n;i++) if(e[i].size()==n-1) rt=i;
	::rt=rt;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int ans=0;
		vector<int> X,Y;
		if(ox==0) X=vector<int>{s};else X=fpath(s,t);
		if(oy==0) Y=vector<int>{t};else Y=fpath(s,t);
		for(int x:X)for(int y:Y)ans+=(ff(x,y)<=r);
		cout<<ans<<"\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(nullptr);
	cin>>Cid>>n;
	for(int i=1;i<n;i++){
		int a,b;cin>>a>>b;
		e[a].push_back(b),e[b].push_back(a);
	}
	cin>>m;
	flower();
}
/*
真的到了这个时候，却只能“却道天凉好个秋” 了啊

但是无论如何，我还是要感谢 OI

再见！祝看到这句话的人，都能在 OI 中收获自己的美好回忆 
*/