#include<bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);i++)
#define for2(i,a,b) for(int i=(a);i<(b);i++)
#define for3(i,a,b) for(int i=(a);i>=(b);i--)
#define for4(i,a) for(auto i:(a))
#define puba push_back
#define pii pair<int,int>
#define mem(a,b) memset((a),(b),sizeof((a)))
#define ll long long
using namespace std;
const int N=5005;
int x,T,n,K;
string s;
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>x>>T;
	while(T--){
		cin>>n>>K;
		cin>>s;
		bool f=0;
		for1(k,s.size(),15){
			for2(i,0,1<<k){
		//for1(k,4,4){
		//	for1(i,10,10){
				bool flag1=0;
				for2(j,0,k){
					bool flag=1;
					for2(ii,j,j+s.size()){
						if(s[ii-j]!='0'+((i>>ii)&1)){
							flag=0;
							break;
						}
					}
					if(flag){
						flag1=1;
						break;
					}
				}
				if(flag1){
					int tot=0;
					for2(ii,0,k){
						for2(jj,ii,k){
							bool flag=0;
							for1(j,ii,jj){
								if(j-ii>=n) break;
								if(s[j-ii]!='0'+((i>>j)&1)){
									if(s[j-ii]>'0'+((i>>j)&1)) tot++;
									flag=1;
									break;
								}
							}
							if(!flag) if(jj-ii+1<n) tot++;
							
						}
					}
					//cout<<tot<<"\n";
					if(tot==K){
						f=1;
						for2(j,0,k) cout<<((i>>j)&1);
						cout<<"\n";
						break;
					}
				}
			}
			if(f) break;
		}
		if(!f) cout<<"Impossible\n";
	}
	
	return 0;
}
/*
13:03

*/
