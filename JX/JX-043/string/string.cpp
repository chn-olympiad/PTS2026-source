#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2005;
const int Mod=998244353;
string to2(int x,int len){
	string res="";
	for(int i=len;i>=1;i--){
		res=res+((x>>(i-1))&1 ? "1" : "0");
	}
	return res;
}
bool dp[N],pre[N];
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int bh,T;
	cin>>bh>>T;
	while(T--){
		int n,k;
		string s;
		cin>>n>>k;
		cin>>s;
		int Soozing_QwQ=0;
		for(int l=0;l<n;l++){
			for(int r=l;r<n;r++){
				if(s.substr(l,r-l+1)<s) Soozing_QwQ++;
			}
		}
		if(Soozing_QwQ>k){
			cout<<"Impossible\n";
			continue;
		}
		
		if(bh>=4 and bh<=6){
			if(n==1){
				cout<<"Impossible\n";
				continue;
			}
			if(n==2){
				if(k<2){
					cout<<"Impossible\n";
					continue;
				}else{
					while(k--){
						cout<<"0";
					}
					cout<<"\n";
				}
				continue;
			}
		}
		
		bool flag=false;
		for(int len=n;len<=15;len++){
			for(int fr=0;fr<=len-n;fr++){
				int bc=len-n-fr;
				for(int f=0;f<(1<<fr);f++){
					for(int b=0;b<(1<<bc);b++){
						string t=to2(f,fr)+s+to2(b,bc);
						int cnt=0;
						for(int l=0;l<len;l++){
							for(int r=l;r<len;r++){
								if(t.substr(l,r-l+1)<s) cnt++;
								if(cnt>k) break;
							}
							if(cnt>k) break;
						}
						if(cnt==k){
							cout<<t<<"\n";
							flag=true;
						}
						if(cnt>k) continue;
						if(flag) break;
					}
					if(flag) break;
				}
				if(flag) break;
			}
			if(flag) break;
		}
		if(!flag){
			cout<<"Impossible\n";
		}
	}
}
