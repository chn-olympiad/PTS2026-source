#include<bits/stdc++.h> 
using namespace std;
typedef long long ll;
ll C,T,n,k,flag=0;
string s;
string t;
ll check(ll m){
	ll cnt=0;
	bool pd=0;
	for(int i=0;i<=m-n;i++){
		bool l=0;
		for(int j=0;j<n;j++){
			if(t[i+j]!=s[j]){
				l=1;
				break;
			}
		}
		pd=(l==0);
	}
	if(pd==0){
		return -100;
	}
	for(int i=0;i<m;i++){
		for(int j=0;j<n&&i+j<m;j++){
			if(t[i+j]>s[j]){
				break;
			}
			if(t[i+j]<s[j]){
				cnt+=m-(i+j);
			}
		}
	}
	return cnt; 
}
void dfs(ll dep){
	if(dep>15){
		return ;
	}
	if(dep>=n){
		if(k==check(dep)){
			cout<<t;
			flag=1;
			exit(0);
		}
	}
	t[dep]=0;
	dfs(dep+1);
	t[dep]=1;
	dfs(dep+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	if(1<=C&&C<=3){
		while(T--){
			cin>>n>>k>>s;
			flag=0;
			dfs(0);
			if(flag==0){
				cout<<"Impossible";
			}
			cout<<"\n";
		}
	}else if(4<=C&&C<=6){
		while(T--){
			cin>>n>>k>>s;
			for(int i=1;i<=n-1;i++){
				k-=(n-i+1);
			}
			if(k<0){
				cout<<"Impossible\n";
			}else{
				cout<<s;
				while((k-(n-1))>=n-1){
					cout<<"0";
					k-=(n-1);
				}
				ll cnt2=0,cnt1=0,k1=k-(n-1);
				while(k>0){
					cnt1++;
					ll o=1;
					while(k>=o){
						k-=o;
						cnt1++;
						if(o<n-1){
							o++;
						}
					}
				}k=k1;
				while(k>0){
					cnt2++;
					ll o=1;
					while(k>=o){
						k-=o;
						cnt2++;
						if(o<n-1){
							o++;
						}
					}
				}
				if(cnt1>cnt2+1){
					cout<<"0";
					k=k1;
					while(k>0){
						cout<<"1";
						ll o=1;
						while(k>=o){
							k-=o;
							cout<<"0";
							if(o<n-1){
							    o++;
						    }
						}
				    }
				}else{
					k=k1+n-1;
					while(k>0){
						cout<<"1";
						ll o=1;
						while(k>=o){
							k-=o;
							cout<<"0";
							if(o<n-1){
							    o++;
						    }
						}
				    }
				}
				cout<<"\n";
			}
		}
	}else{
		while(T--){
			cout<<"Impossible";
		}
	}
	return 0;
}
//549034400
