#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define REP(i,x,y) for(int i=(x);i>=(y);i--)
#define fastIO ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
const int N=303;
const int M=3003;
int cid,T,n,k;
string s;
namespace Brute{ bool Sol=0;
	int p[20];
	bool Check(int m){ string t; int tot=0; bool Sam=0;
		rep(i,1,m){ t="";
			rep(j,i,m){ t+=char(p[j]+'0');
				if(t<s) ++tot; 
                if(tot>k) return 0;
				if(t==s) Sam=1;
			}
		}
		return (tot==k&&Sam);
	}
	void dfs(int x,int Up){
		if(x==Up+1){
			if(Check(Up)){
				rep(i,1,Up) cout<<p[i]; 
                cout<<'\n'; Sol=1;
			}
			return;
		}
		p[x]=0; dfs(x+1,Up);
		if(Sol) return;
		p[x]=1; dfs(x+1,Up);
		p[x]=0;
	}
	void Main(){ Sol=0;
		rep(i,1,15){
			dfs(1,i);
			if(Sol) return;
		}
		cout<<"Impossible\n";
	}
}
namespace Spec1{
	int f[3003],g[3003],lst[3003];
	void Main(){ f[0]=0;
		if(k<n*(n-1)/2||n==1){
			cout<<"Impossible\n"; return;
		}
		rep(i,1,n-1) g[i]=i*(i+1)/2;
		rep(i,n,k) g[i]=g[i-1]+n-1;
		rep(i,1,k){ f[i]=2e9;
			rep(j,1,i){ if(i<g[j]) break;
				if(f[i]>f[i-g[j]]+j+1){
					f[i]=f[i-g[j]]+j+1;
					lst[i]=j;
				}
			}
		}
		for(int i=k;i;i=i-g[lst[i]]){
			rep(j,1,lst[i]) cout<<0;
			if(i^g[lst[i]]) cout<<1;
		}
		cout<<'\n';
	}
}
namespace Spec2{
	void Main(){
		
	}
}
void Main(){ cin>>n>>k>>s;
	if(cid<=3) Brute::Main();
	else if(cid<=6) Spec1::Main();
	else if(cid<=9) Spec2::Main();
}
signed main(){ 
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>cid>>T;
    while(T--) Main();
    return 0;
}
