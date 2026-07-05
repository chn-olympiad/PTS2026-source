#include<bits/stdc++.h>
#define int long long
using namespace std;
bool s[205],ans[205];
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	int c,t,n,k;
	cin>>c>>t;
	while(t--){
		int n,k;cin>>n>>k;
		for(int i=0;i<n;i++){
			char t;cin>>t;
			s[i]=t-'0';
		}
		if(n<=15){
			bool flg=0;
			for(int ss=0;ss+n<=15&&!flg;ss++){
				for(int i=0;i<=ss&&!flg;i++){
					int j=ss-i;
					for(int i1=0;i1<(1<<i)&&!flg;i1++){
						for(int j1=0;j1<(1<<j)&&!flg;j1++){
							for(int k1=0;k1<(ss+n)&&!flg;k1++){
//								cout<<k1<<" "<<i<<"\n";
								if(k1<i){
									ans[k1]=i1&(1<<k1);
								}
								else if(i<=k1&&k1<i+n){
									ans[k1]=s[k1-i];
									
								}
								else{
									ans[k1]=j1&(1<<(k1-i-n));
								}
							}
							int sum=0;
							for(int k1=0;k1<(ss+n);k1++){
								bool f=0;
								for(int k2=k1;k2<(ss+n);k2++){
									if(ans[k2]<s[k2-k1]) f=1;
									if(ans[k2]>s[k2-k1]&&!f){
										k2=(ss+n);
									}
									else if(ans[k2]==s[k2-k1]&&k2-k1+1==n&&!f){
										k2=ss+n;
									}
									else sum++;
//									cout<<k1<<" "<<k2<<" "<<sum<<"\n";
//									cout<<s[0]<<" "<<ans[0]<<"\n";
								}
							}
							if(sum==k){
								for(int k1=0;k1<(ss+n);k1++){
									cout<<ans[k1];
								}
								puts("");flg=1;
//								cout<<i<<" "<<j<<"\n";
							}
						}
					}
				}
			}
			if(!flg) puts("Impossible");
		}
//		else{
//			
//		}
	}
	return 0;
}
//15ptsÒÅº¶Àë³¡ 
