#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define up(i,j,k,l) for(int i=j;i<=k;i+=l)
#define down(i,j,k,l) for(int i=j;i>=k;i-=l)
using namespace std;
const int N=2e2+10,M=2e3+10,MAXT=15;
int n,k;
string s;
char t[MAXT+10];
bool check(int l)
{
	bool zc=false;
	up(i,1,l-n+1,1){
		bool p=true;
		up(j,i,i+n-1,1){
			if(s[j-i+1]!=t[j]){
				p=false;
				break;
			}
		}
		if(p){
			zc=true;
			break;
		}
	}
	int res=0;
	up(i,1,l,1){
		up(j,i,l,1){
			string p=" ";
			up(k,i,j,1){
				p.push_back(t[k]);
			}
			if(p<s){
				res++;
			}	
		}
	}
	return (res==k && zc);
}
int calc(int l)
{
	int res=0;
	up(i,1,l,1){
		res+=min(l,n+i-1)-i;
	}
	return res;
}
int d[M];
void solve()
{
	cin>>n>>k>>s;
	up(i,1,M-10,1){
		d[i]=calc(i+1);
	}
	s=" "+s;
	up(l,n,MAXT,1){
		for(int i=0;i<(1<<l);i++){
			up(j,1,l,1){
				t[j]='0';
			}
			up(j,0,l-1,1){
				if((i>>j)&1){
					t[j+1]='1';
				}
			} 
			if(check(l)){
				up(j,1,l,1){
					cout<<t[j];
				}
				cout<<endl;
				return;
			}
		}		
	}
	bool ql=true,qy=true;
	up(i,1,n,1){
		if(s[i]=='1'){
			ql=false;
		}
		else{
			qy=false;
		}
	}
	if(ql){
		int lenl=M-10,fg=0;
		vector<int> ans;
		while(k){
			if(d[lenl]<=k){
				if(fg==0 && lenl<n){
					puts("Impossible");
					return;
				}
				if(fg){
					ans.push_back(1);
				}
				up(i,1,lenl,1){
					ans.push_back(0);
				}	
				k-=d[lenl];
				fg=1;	
			}
			lenl--;
			if(lenl==0){
				puts("Impossible");
				return;
			}
		}
		for(auto bl:ans){
			cout<<bl;
		}
		cout<<endl;
		return;
	}
	puts("Impossible");
	return;
} 
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,_=1;
	cin>>c>>_;
	up(i,1,_,1){
		solve();
	}
	return 0;
} 
/*
val[i]=calc(i+1);
dp[i+val[j]]|=dp[i];
pre[i+val[j]]=i;
*/
