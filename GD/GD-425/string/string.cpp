#include <bits/stdc++.h>
using namespace std;
const int N=205;
int n,l,k,a[N],ans[N];
inline bool check(int l,int r){
	for (int i=1,j=l;i<=n&&j<=r;++i,++j){
		if (a[i]>ans[j]){
			return 1;
		}
		else if (a[i]<ans[j]){
			return 0;
		}
	}
	return n>r-l+1;
}
inline bool dfs(int x){
	if (x>l){
		int f2=0,kp=0;
		for (int i=1,j=n;j<=l;++i,++j){
			bool f=1;
			for (int o=i;o<=j;++o){
				if (ans[o]!=a[o-i+1]){
					f=0;
					break;
				}
			}
			if (f){
				f2=1;
				break;
			}
		}
		if (f2){
			for (int i=1;i<=l;++i)
				for (int j=i;j<=l;++j) if (check(i,j)) ++kp;
			if (kp!=k) return 0;
			for (int i=1;i<=l;++i) cout <<ans[i];
			cout <<endl;
			return 1;
		}else{
//			if (f2) cout <<l<<' '<<kp<<endl;
			return 0;
		}
	}
	ans[x]=0;
	if (dfs(x+1)) return 1;
	ans[x]=1;
	return dfs(x+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin >>c>>t;
	while (t--){
		cin >>n>>k;
		for (int i=1;i<=n;++i){
			char c;
			cin >>c;
			a[i]=(int)c-48;
//			a_=a_*2+a[i];
		}
		if (c>=1&&c<=3){
			bool flag=0;
			for (l=n;l<=15;++l){
				if (dfs(1)){
					flag=1;
					break;
				}
			}
			if (flag==0) cout <<"Impossible\n";
		}
		else if (c>=4&&c<=6){
			if (k<(n-1)*(n+2)/2){
				cout <<"Impossible\n";
				continue;
			}
			int flag=0,ans=0;
			for (int i=1000;i>=n-2;--i){
				if (ans+(n-1)*(2*i-n+2)/2<=k){
					ans+=(n-1)*(2*i-n+2)/2;
//					cout <<ans<<endl;
					if (flag) cout <<1;
					else flag=1;
					for (int j=1;j<=i;++j) cout <<'0';
				}
				if (ans==k) break;
			}
			if (ans<k){
				for (int i=n-3;i>=1;--i){
					if (ans+i*(i+1)/2<=k){
						ans+=i*(i+2)/2;
						cout <<1;
						for (int j=1;j<=i;++j) cout <<'0'; 
						++i;
					}
				}
			}
//			cout <<ans;
			cout <<'\n';
		} 
	}
	return 0;	
}
