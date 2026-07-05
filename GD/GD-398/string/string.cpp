#include<bits/stdc++.h>
#define LL long long
#define rint register int
#define P(i,s,t) for(register int i=s;i<=t;++i)
#define S(i,t,s) for(register int i=t;i>=s;--i)
using namespace std;
const int N=205;
bool TT;
int n,o,kk,k;
string s,ss;
char t[N];
void dfs(int x){
	if(x>o){
		kk=0;
		
		P(l,1,o){
			TT=1;
			P(r,0,n-1){
				
				if(t[r+l]!=s[r]){
					TT=0;
					break;
				}
				
			}
			if(TT)break;
		}
		if(TT){
			TT=0;
			P(l,1,o){
				ss="";
				P(r,l,o){
					ss+=t[r];
					if(ss>=s) break;
					kk++;
				}
			}
			if(kk==k) TT=1;
		}
			
		return ;
	}
	t[x]='0',dfs(x+1);
	if(TT) return ;
	t[x]='1',dfs(x+1);
}

void solve(){
	cin>>n>>k>>s,TT=0;
	
	
	for(o=n;o<=15;++o){
		dfs(1);
		if(TT){
			P(i,1,o) cout<<t[i];
			cout<<'\n';
			return ;
		}
	}
	if(!TT) cout<<"Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int C,T;
	cin>>C>>T;
	while(T--) solve();
	return 0;
}
