#include<bits/stdc++.h>
#define ll long long
#define ve vector
#define pb push_back
#define lowbit ((x)&(-(x)))
#define p_q priority_queue
#define INF 0x3f3f3f3f
using namespace std;
namespace cute_fzj_kuai_ruarua{
	int ID,n,rt,m;
	ve<int>tr[100005];
	void main(){
		cin>>ID>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			tr[x].pb(y);
			tr[y].pb(x);
		}
		for(int i=1;i<=n;i++) if(tr[i].size()==n-1) rt=i;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(n==2){
					if(s==t) cout<<1<<endl;
					else cout<<(int)(r>=2)<<endl;
				}else{
					if(s==rt){
						if(t==s) cout<<1<<endl;
						else cout<<(int)(r>=2)<<endl;
					}else{
						if(t==s) cout<<1<<endl;
						else if(t==rt) cout<<(int)(r>=2)<<endl;
						else cout<<(int)(r>=3)<<endl;
					}
				}
			}
		}
	}
}
using namespace cute_fzj_kuai_ruarua;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cute_fzj_kuai_ruarua::main();
	return 0;
}
