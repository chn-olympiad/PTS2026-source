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
	constexpr int N=static_cast<int>(205),P=998244353;
	constexpr int inf=static_cast<int>(1e9);
	int n,k;string s,sans;
	int ans,d[N];
	void dfs(int x,int less,bool has){
		if(x>15)return ;
		d[x]=0;
		int newless=less;
		bool newhas=has;
		up(l,1,x){
			string t;
			up(i,l,x)t+=(d[i]+'0');
			if(t<s)newless++;
			if(t==s)newhas=true;
		}
//		up(i,1,x)cout<<d[i];cout<<'\n'<<newless<<' '<<newhas<<'\n';
		if(newless<=k){
			if(newless==k&&newhas){
				if(x<ans){
					ans=x;
					sans="";
					up(i,1,x)sans+=(d[i]+'0');
				}return ;
			}
			else dfs(x+1,newless,newhas);
		}
		d[x]=1;newless=less;newhas=has;
		up(l,1,x){
			string t;
			up(i,l,x)t+=(d[i]+'0');
			if(t<s)newless++;
			if(t==s)newhas=true;
		}
//		up(i,1,x)cout<<d[i];cout<<'\n'<<newless<<' '<<newhas<<'\n';
		if(newless<=k){
			if(newless==k&&newhas){
				if(x<ans){
					ans=x;
					sans="";
					up(i,1,x)sans+=(d[i]+'0');
				}return ;
			}
			else dfs(x+1,newless,newhas);
		}
	}
	inline void SOLVE(){
		sans="";ans=inf;cin>>n>>k>>s;
		dfs(1,0,false);if(ans>=inf)cout<<"Impossible\n";
		else cout<<sans<<'\n';
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
	int _=1;cin>>_>>_;while(_--)my::SOLVE();return 0;
}
