#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=3e3+5;
int C,T,n,k,f[N];
string s,L;
vector<int>dp[N];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(1<=C&&C<=3){
			L="000000000000000";
			bool dd=1;
			for(int y=n;y<=15;y++){
				for(int S=0;S<(1<<y);S++){
					int p=0;
					bool equalchecker=0;
					for(int i=0;i<y;i++){
						if((1<<i)&S){
							L[i]='1';
						}else{
							L[i]='0';
						}
					}
					for(int le=0;le<y;le++){
						bool ddd=1;
						for(int ri=le;ri<y;ri++){
							if(ri-le>=n){
								p++;
								continue;
							}
							if(s[ri-le]>L[ri]){
								ddd=0;
								p++;
							}else if(s[ri-le]==L[ri]){
								if(ddd&&ri-le==n-1){
									equalchecker=1;
									break;
								}
								p++;
							}else{
								if(ddd){
									break;
								}
								p++;
							}
						}
					}
//					cout<<L<<" "<<p<<endl;
					if(equalchecker==0){
						continue;
					}
					if(p==k){
						dd=0;
						for(int i=0;i<y;i++){
							if((1<<i)&S){
								cout<<1;
							}else{
								cout<<0;
							}
						}
						cout<<endl;
						break;
					}
				}
				if(dd==0){
					break;
				}
			}
			if(dd){
				cout<<"Impossible"<<endl;
			}
		}else if(4<=C&&C<=6){
			if(n==1){
				cout<<"Impossible"<<endl;
				continue;
			}else if(n==2){
				for(int i=1;i<=k;i++){
					cout<<0;
				}
				cout<<endl;
				continue;
			}
			if((n+2)*(n-1)/2>k){
				cout<<"Impossible"<<endl;
				continue;
			}else if((n+2)*(n-1)/2==k){
				cout<<s<<endl;
				continue;
			}
			for(int i=1;i<=k;i++){
				dp[i].clear();
				f[i]=0x3f3f3f3f;
			}
			int p=k,q;
//			bool d=1;
//			while((n+2)*(n-1)/2<=p){
				q=n;
				while((ll)(q+q-n+2)*(n-1)/2<=p){
					dp[(q+q-n+2)*(n-1)/2].push_back(q);
					f[(q+q-n+2)*(n-1)/2]=q;
					q++;
				}
//				if(d){
//					d=0;
//				}else{
//					cout<<1;
//				}
//				q--;
//				for(int i=1;i<=q;i++){
//					cout<<0;
//				}
//				p=p-(q+q-n+2)*(n-1)/2;
//			}
//			while(p){
				q=1;
				while((ll)(q+1)*q/2<=p){
					if(q>=n){
						break;
					}
					if(dp[(q+1)*q/2].size()!=0){
						if(dp[(q+1)*q/2][0]>q){
							dp[(q+1)*q/2].pop_back();
						}else{
							q++; 
							continue;
						}
					}
					dp[(q+1)*q/2].push_back(q);
					f[(q+1)*q/2]=q;
					q++;
				}
//				if(d){
//					d=0;
//				}else{
//					cout<<1;
//				}
//				q--;
//				for(int i=1;i<=q;i++){
//					cout<<0;
//				}
//				p=p-(q+1)*q/2;
//			}
//			cout<<endl;
			for(int i=1;i<=k;i++){
				for(int j=1;j<i;j++){
					if(f[j]+f[i-j]+1<f[i]){
						f[i]=f[j]+f[i-j]+1;
					}
				}
//				cout<<f[i]<<" "<<i<<endl;
				for(int j=1;j<i;j++){
					if(f[j]+f[i-j]+1==f[i]){
						dp[i].clear();
						for(int u=0;u<dp[j].size();u++){
							dp[i].push_back(dp[j][u]);
						}
						for(int u=0;u<dp[i-j].size();u++){
							dp[i].push_back(dp[i-j][u]);
						}
						break;
					}
				}
			}
			for(int i=0;i<dp[k].size();i++){
				if(i>0){
					cout<<1;
				}
				for(int j=1;j<=dp[k][i];j++){
					cout<<0;
				}
			}
			cout<<endl;
		}
	}
	return 0;
}
//Win@2026SX_Day1#AK!
