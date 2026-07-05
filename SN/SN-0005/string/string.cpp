#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pr pair<int,int>
#define vi vector<int>
#define pb push_back
#define ptn putchar('\n');
#define For(i,l,r) for(int i=l;i<=r;i++)
#define Rof(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=5e3+10,mod=998244353;int TT,TID,tcase;
int n,m;
string s;
void Solve(){
	cin>>n>>m>>s;
	if(TID<=3){
		For(pp,1,15){
			For(i,0,(1<<pp)-1){
				int ff=0,ans=0;
				For(j,0,pp-1){
					For(k,j,pp-1){
						int f=1;
						For(o,0,min(n-1,k-j)){
							if(s[o]-'0'>((i>>j+o)&1)){
								ans++;f=0;
								break;
							}
							else if(s[o]-'0'<((i>>j+o)&1)){
								f=0;break;
							}
						}
						if(f){
							if(k-j+1<n)ans++;
							else ff=1;
						}
					}
				}
//				if(i==14){
//					cout<<ans<<endl;
//				}
				if(ff&&ans==m){
					printf("YES\n");
					For(j,0,pp-1)if(i&(1<<j))putchar('1');else putchar('0');
					ptn;
					return;
				}
			}
		}
		printf("IMPOSSIBLE\n");
		return;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>TID>>TT;
	for(tcase=1;tcase<=TT;tcase++)Solve();
	return 0;
}
