#include<iostream>
#include<vector>
using namespace std;
int c;
int n;
vector<int> g[100010];
int leaf[100010];
struct node{
	int siz;
	int k;
};
int d2[100010],mind2;
int m;
void dfs(int now,int from){
	if(g[now].size()==1 && g[now].front()==from){
		leaf[now]=1;
		return ;
	}
	int is=1;
	for(int it:g[now]){
		if(it==from) continue;
		dfs(it,now);
		if(!leaf[it])is=0;
	}
	if(is){
		d2[now]=g[now].size()-1;
		mind2=min(mind2,d2[now]);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.ouy","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;++i){
		int x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		for(int i=0;i<=n;++i) leaf[i]=d2[i]=0;
		mind2=0x3f3f3f3f;
		cin>>s>>t>>ox>>oy>>r;
//		cout<<ox<<oy;
		if(ox==0 && oy==0){
			dfs(s,0);
			if(d2[t]==mind2 || leaf[t]){
				cout<<1<<endl;
			}
			else{
				cout<<0<<endl;
			}
		}
	}
}
