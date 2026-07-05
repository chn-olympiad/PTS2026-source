#include <bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=100020;
int n,m,c,cnt,ans;
int k,s,t,ox,oy,r;
int a[N];
vector<int>g[N];
struct node{
	int fl,sum,id;
}f[N];
bool cmp(node x,node y){
	if(x.fl!=y.fl){
		return x.fl>y.fl;
	}else{
		return x.sum>y.sum;
	}
}
void dfs0(int u,int fa){
    for(int v:g[u]){
        if(v==fa)continue;
        dfs0(v,u);
        f[u].fl=max(f[u].fl,f[v].fl+1);
        f[u].sum+=f[v].sum;
    }
}
void solve(){
	cin>>n;
	int u,v;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>m;
	if(c==1){
		k=1;
		for(int i=1;i<=n;i++){
			if(g[i].size()>1){
				k=i;
				break;
			}
		}
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				cout<<1<<endl;
				continue;
			}
			if(ox==0&&oy==0){
				if(s==k||t==k){
					cout<<(2<=r)<<endl;
				}else{
					cout<<(3<=r)<<endl;
				}
			}
			if((ox==0&&oy==1)||(ox==1&&oy==0)){
				if(s==k||t==k){
					cout<<1+(2<=r)<<endl;
				}else{
					cout<<1+(2<=r)+(3<=r)<<endl;
				}
			}
			if(ox==1&&oy==1){
				if(s==k||t==k){
					cout<<2+(2<=r)*2<<endl;
				}else{
					cout<<3+(2<=r)*4+(3<=r)*2<<endl;
				}
			}
		}
	}
	if(c==5||c==6||c==7||c==8){
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			for(int i=1;i<=n;i++){
				f[i].fl=0;
				f[i].sum=1;
				f[i].id=i;
			}
			dfs0(s,0);
			sort(f+1,f+1+n,cmp);
			int k=1;
			for(int i=1;i<=n;i++){
				//cout<<f[i].sum<<" ";
				if(i!=1){
					if(f[i].fl!=f[i-1].fl||f[i].sum!=f[i-1].sum){
						k++;
					}
				}
				if(f[i].id==t){
					cout<<(k<=r)<<endl;
					break;
				}
			}
		}
	}
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int t=1;
    cin>>c;
    while(t--){
        solve();
    }
    return 0;
}
