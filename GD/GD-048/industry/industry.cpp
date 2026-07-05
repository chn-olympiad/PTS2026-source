#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int C,n,q;
vector<int> t[2005];
string a[4005],tmp;
bool p[2005];
void dfs(int c,int f){
	vector<string> qwq;
	for(auto i:t[c])
	if(i!=f)dfs(i,c),qwq.emplace_back(a[i]);
	sort(qwq.begin(),qwq.end());
	if(qwq.empty())a[c]="1";
	else{
		a[c]="0";
		for(auto i:qwq)a[c]+='0',a[c]+=i;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout); 
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>C>>n;
	for(int i=1,x,y;i<n;++i)cin>>x>>y,t[x].emplace_back(y),t[y].emplace_back(x);
	cin>>q;
	for(int i=1,x,y,o1,o2,c,cnt;i<=q;++i){
		cin>>x>>y>>o1>>o2>>c;
		dfs(x,0);cnt=1;
		for(int j=1;j<=n;++j)
			cnt+=(a[y]>a[j]);
		cout<<(cnt<=c)<<'\n';
	}
	return 0;
} 
/*
可持久化平衡树维护这个东西即可获得52pts
但是我怎么这个都调不出来 
*/
