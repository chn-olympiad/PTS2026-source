#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);cout.tie(nullptr);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;cin>>s;
		bool flag=0;
		for(int le=n;le<=15;le++){
			for(int i=0;i<(1<<le);i++){
				string now="";
				for(int j=0;j<le;j++){
					if((i>>j)&1){
						now+='1';
					}else{
						now+='0';
					}
				}
//				cout<<now<<'\n';
				int nw=0,flg=0;
				for(int l=0;l<le;l++){
					for(int r=l;r<le;r++){
						bool fg=1;
						for(int k=l;k<=min(r,l+n-1);k++){
							if(now[k]<s[k-l]){
								nw++;fg=0;
								break;
							}
							if(now[k]>s[k-l]){
								fg=0;
								break;
							}
						}
						if(fg){
							if((r-l+1)<(int)s.size()) nw++;
							if((r-l+1)==(int)s.size()) flg=1;
						}
					}
				}
				if(nw==k&&flg){
					cout<<now<<'\n';
					flag=1;
					break;
				}
			}
			if(flag) break;
		}
		if(!flag){
			cout<<"Impossible\n";
		}
	}
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/

//#include<bits/stdc++.h>
//using namespace std;
//int c,t,go[70]={0,1,3,6,10,15,21,28,36,45,55,66,78,91,105,120,136,153,171,190,210,231,253,276,300,325,351,378,406,435,465,496,528,561,595,630,666,703,741,780,820,861,903,946,990,1035,1081,1128,1176,1225,1275,1326,1378,1431,1485,1540,1596,1653,1711,1770,1830,1891,1953,2016};
//int ans[5010],cnt;
//
//signed main(){
//	freopen("string2.in","r",stdin);
//	freopen("string2.out","w",stdout);
//	ios::sync_with_stdio(false);
//	cin.tie(nullptr);cout.tie(nullptr);
//	cin>>c>>t;
//	while(t--){
//		cnt=0;
//		int n,k;
//		cin>>n>>k;
//		string s;cin>>s;
//		int now=n*(n+1)/2-1;
//		if(k<now){
//			cout<<"Impossible\n";
//			continue;
//		}else if(k==now){
//			cout<<s<<'\n';
//			continue;
//		}
//		if(s[0]=='0'){
//			k-=now;
//			int del=n-1;
//			string ans=s;
//			while(k>0){
//				if(k>=del){
//					k-=del;
//					ans+='0';
//					if(del+1<n) del+=1;
//				}else{
//					ans+='1';
//					del=1;
//				}
//			}
//			cout<<ans<<'\n';
//		}
//	}
//}
/*
0 5
7 2000
0000000
0000000000000000000000000000000000000000000000000000000000000010000000001010
00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
*/
