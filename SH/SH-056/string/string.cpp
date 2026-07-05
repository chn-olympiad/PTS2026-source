#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define rrep(i,r,l) for(int i=r;i>=l;i--)
#define pb push_back
#define stf shrink_to_fit
using namespace std;
typedef long long ll;
int n,k;
string s;
namespace s1{
    void solve(){
        int mx=(1<<17)-1;
        rep(i,0,mx){
            string t;
            int j=i;
            while(j){
                t=char(j%2+'0')+t;
                j/=2;
            }
            if(t.empty()){
				t="0";
			}
            assert(t.size()<=17);
            bool f=false;int cnt=0;
            rep(l,1,t.size()-1){
                rep(r,l,t.size()-1){
                    string x=t.substr(l,r-l+1);
                    if(x==s){
                        f=true;
                    }else if(x<s){
                        cnt++;
                    }
                }
            }
            if(f&&cnt==k){
                cout<<t.substr(1)<<endl;
                return;
            }
        }
        cout<<"Impossible\n";
    }
}
namespace s2{
    int F(int a,int b){
        if(a<=b) return a*(a+1)/2-1+(b-a)*(a-1);
        else return b*(b+1)/2;
    }
    ll f[3005][2],g[3005];
    void solve(){
        int n=s.size();
        rep(i,0,k){
            f[i][0]=f[i][1]=1e18;
        }
        f[0][0]=-1;
        rep(i,1,3000){
            g[i]=F(n,i);
            rep(j,g[i],k){
				//cout<<j<<" "<<j-x<<" "<<f[j-x]<<" "<<min(f[j],f[j-x]+i+1)<<endl;
				if(i<n){
					f[j][0]=min(f[j][0],f[j-g[i]][0]+i+1);
				}else{
					f[j][1]=min(f[j][1],f[j-g[i]][0]+i+1);
				}
                f[j][1]=min(f[j][1],f[j-g[i]][1]+i+1);
            }
        }
        if(f[k][1]==1e18){
			cout<<"Impossible"<<endl;
			return;
		}
		int x=1;
		string s;
		while(k){
			rep(j,1,3000){
				if(k>=g[j]&&f[k][x]==f[k-g[j]][x]+j+1){
					rep(i,1,j){
						s+='0';
					}
					s+='1';
					k-=g[j];
					continue;
				}
				if(j>=n&&k>=g[j]&&f[k][x]==f[k-g[j]][0]+j+1){
					rep(i,1,j){
						s+='0';
					}
					s+='1';
					k-=g[j];
					x=0;
					continue;
				}
			}
		}
		assert(k==0);
        rrep(i,s.size()-2,0){
            cout<<s[i];
        }
        cout<<endl;
    }
}

int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        if(c==4||c==5||c==6){
            s2::solve();
        }else{
            s1::solve();
        }
    }
    return 0;
}
