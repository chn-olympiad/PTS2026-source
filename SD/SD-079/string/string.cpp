#include<iostream>
#include<algorithm>
#include<cstring>
#include<vector>

#define ll long long

using namespace std;

int c,T;

int n,k;

string s;

int flag=0,t[1010];

void dfs(int len,int i){
	if(flag) return ;
	if(i==len){
		int cnt=0,fff=0;
		for(int le=1;le<=len;le++){
			for(int l=1;l+le-1<=len;l++){
				int r=l+le-1,ff=0,ffff=0;
				for(int j=l;j<=r;j++){
					if(j-l==s.size()-1&&t[j]+'0'>s[j-l]){
						ff=1;
						break;
					}
					if(j-l==s.size()-1&&t[j]+'0'==s[j-l]){
						ff=1;
						fff=1;
						break;
					}
					if(t[j]+'0'>s[j-l]){
						ff=1;
						break;
					}else if(t[j]+'0'<s[j-l]) break;
				}
				if(!ff) cnt++;
			}
		}
//		if(t[1]==0&&t[2]&&!t[3]&&t[4]&&len==4){
//			cout<<cnt<<" "<<fff<<"\n";
//		}
		if(cnt==k&&fff){
			for(int i=1;i<=len;i++){
				cout<<t[i];
			}
			cout<<"\n";
			flag=1;
		}
		return ;
	}
	t[i+1]=0;
	dfs(len,i+1);
	t[i+1]=1;
	dfs(len,i+1);
}

void ssolve(int kk){
	cout<<1;
	int m=1;
	for(;;m++){
		ll x=(m>=n-1?1ll*(2*m-n+2)*(n-1)/2:m*(m+1)/2);
		if(x>kk){
			m--;
			break;
		}
	}
	ll x=(m>=n-1?1ll*(2*m-n+2)*(n-1)/2:m*(m+1)/2);
	for(int i=1;i<=m;i++) cout<<0;
	if(x==kk){
		cout<<"\n";
		return ;
	}else{
		ssolve(kk-x);
	}
}
ll ans=0;
int solve(int kk){
	ans++;
	int m=1;
	for(;;m++){
		ll x=(m>=n-1?1ll*(2*m-n+2)*(n-1)/2:m*(m+1)/2);
		if(x>kk){
			m--;
			break;
		}
	}
	ll x=(m>=n-1?1ll*(2*m-n+2)*(n-1)/2:m*(m+1)/2);
	for(int i=1;i<=m;i++) ans++;
	if(x==kk){
		return ans;
	}else{
		solve(kk-x);
		return ans;
	}
}

int main(){
	//freopen
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(c>=4&&c<=6){
			int m=1,kyogre=0,mi=0x3f3f3f3f,mx;
			for(m=n;;m++){
				ll x=1ll*(2*m-n+2)*(n-1)/2;
				ans=0;
				if(m==n&&x>k){
					kyogre=1;
					break;
				}
				if(x>k){
					m--;
					break;
				}else if(m>n){
					int mm=m-1;
					ll xxx=1ll*(2*mm-n+2)*(n-1)/2;
					int xx=solve(k-xxx);
					if(xx+mm<mi){
						mi=xx+mm;
						mx=mm;
					}
				}
			}
			if(kyogre){
				cout<<"Impossible\n";
				continue;
			}
			ll x=1ll*(2*m-n+2)*(n-1)/2;
			if(x==k){
				for(int i=1;i<=m;i++) cout<<0;
				cout<<"\n";
				continue;
			}else{
				ans=0;
				int xx=solve(k-x);
				if(xx+m<mi){
					mi=xx+m;
					mx=m;
				}
				for(int i=1;i<=mx;i++){
					cout<<0;
				}
				ssolve(k-x);
				continue;
			}
			continue;
		}
		flag=0;
		for(int i=1;i<=15;i++){
			dfs(i,0);
			if(flag) break;
		}
		if(!flag) cout<<"Impossible\n";
	}
	
	return 0;
}

