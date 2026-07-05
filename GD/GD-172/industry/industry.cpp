#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
#define ll long long
#define N 100005
using namespace std;
int C,n,m;
vector<int>e[N];
void solveA(){
	int s,t,ox,oy,r;
	int root=0;
	for(int i=1;i<=n;i++) if(e[i].size()==n-1) root=i;
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		int num=0;
		if(ox==0&&oy==0||s==t){
			if(s==t)
				num=(r>=1);
			else if(s==root) num=(r>=2);
			else if(t==root) num=(r>=2);
			else num=(r>=3);
		}
		else if(ox==0&&oy==1){
			if(s==root) num=(r>=1)+(r>=2);
			else if(t==root) num=(r>=1)+(r>=2);
			else num=(r>=1)+(r>=2)+(r>=3);
		}
		else if(ox==1&&oy==0){
			if(s==root) num=(r>=1)+(r>=2);
			else if(t==root) num=(r>=1)+(r>=2);
			else num=(r>=1)+(r>=2)+(r>=3); 
		}
		else if(ox==1&&oy==1){
			if(s==root) num=(r>=1)+(r>=2)+(r>=1)+(r>=2);
			else if(t==root) num=(r>=1)+(r>=2)+(r>=1)+(r>=2);
			else num=(r>=1)*3+(r>=2)*4+(r>=3)*2; 
		}
		printf("%d\n",num);
	}
//	cout<<root<<endl;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&C,&n);
	int u,v;
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		e[u].pb(v),e[v].pb(u);
	}
	scanf("%d",&m);
	if(C<=1) solveA(); 
	return 0;
}
