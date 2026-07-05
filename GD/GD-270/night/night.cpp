#include <bits/stdc++.h>
#define up(a,b,c) for(int (a)=(b);(a)<=(c);(a)++)
#define dn(a,b,c) for(int (a)=(b);(a)>=(c);(a)--)
#define fst first
#define sed second
#define Max(x,y) (((x)>(y))?(x):(y))
#define Min(x,y) (((x)<(y))?(x):(y))
#define Abs(x) (((x)<0)?(-(x)):(x))
using namespace std;
using ui=unsigned int;using ll=long long;using ull=unsigned long long;
using db=double;using ldb=long double;using pii=pair<int,int>;
using pll=pair<ll,ll>;using pil=pair<int,ll>;using pli=pair<ll,int>;
using vi=vector<int>;using vl=vector<ll>;using vpi=vector<pii>;
using vpl=vector<pll>;using vpil=vector<pil>;using vpli=vector<pli>;
namespace my{
	constexpr int N=static_cast<int>(255),P=998244353;
	constexpr int inf=static_cast<int>(1e9);
	int n,m,a[N],b[N];
	int ans[N];
	bool end=false;
	void dfs(int x){
		if(end)return ;
		if(x>n-m){
			deque<int>dq;
			up(i,1,n)dq.push_back(a[i]);
			up(i,1,n-m){
				if(ans[i]==1){
					int x=dq.front();dq.pop_front();
					int y=dq.front();dq.pop_front();
					dq.push_back((x^y));
				}
				else {
					int x=dq.back();dq.pop_back();
					int y=dq.back();dq.pop_back();
					dq.push_front((x^y));
				}
			}vi t;
			up(i,1,m)t.push_back(dq.front()),dq.pop_front();
//			up(i,1,n-m)cout<<ans[i]<<" \n"[i==n-m];
//			up(i,0,m-1)cout<<t[i]<<" \n"[i==m-1];
			bool flag=true;
			up(i,1,m)if(t[i-1]!=b[i]){
				flag=false;
				break;
			}
			if(flag){
				end=true;
				return ;
			}
			return ;
		}
		ans[x]=1;
		dfs(x+1);
		if(end)return ;
		ans[x]=2;
		dfs(x+1);
	}
	inline void SOLVE(){
		end=false;
		cin>>n>>m;
		up(i,1,n-m)ans[i]=0;
		up(i,1,n)cin>>a[i];
		up(i,1,m)cin>>b[i];
		if(m>n){
			cout<<"No\n";
			return ;
		}
		dfs(1);
		if(end){
			cout<<"Yes\n";
			up(i,1,n-m)cout<<ans[i]<<' ';
			cout<<'\n';
		}else cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
	int _=1;cin>>_>>_;while(_--)my::SOLVE();return 0;
}
