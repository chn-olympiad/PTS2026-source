#include <bits/stdc++.h>
#define int long long 
using namespace std;
int c,t;
int n,k;
string s;
int zflag=0,ans_tot=0;
string ans_s="";
//int up=0;
void dfs(int x,string T){
//	up++;
//	cout<<x<<" "<<T<<'\n';
	if(x-1>=ans_tot&&zflag==1){
		return ;
	}
	if(x>=n+1){
//		int dp=0;
//		if(T=="001100"){
//			dp=1;
//		}
		int flag=0;
		for(int i=0;i+n-1<=x-2;i++){
			int uflag=1;
			for(int j=i;j<=i+n-1;j++){
				if(T[j]!=s[j-i]){
					uflag=0;
					break;
				}
			}
			if(uflag==1){
				flag=1;
				break;
			}
		}
//		if(dp==1){
//			cout<<flag<<'\n';
//		}
//		if(flag==0){
//			return ;
//		}
//		cout<<x<<" "<<T<<'\n';
//		for(int i)
        int ans=-1;
        if(flag==1){
        	ans=0;
			for(int i=0;i<=x-2;i++){
				for(int j=i;j<=x-2;j++){
					string us="";
					for(int k=i;k<=j;k++){
//						up++;
						us+=T[k];
					}
					if(us<s){
						ans++;
					}
				}
			}
//			if(dp==1){
//				cout<<ans<<'\n';
//			}
		}
		if(ans==k&&flag==1){
//			if(dp==1){
//				cout<<flag<<" "<<zflag<<" "<<ans_tot<<'\n';
//			}
			if(zflag==0||(zflag==1&&x-1<ans_tot)){
				zflag=1;
				ans_tot=x-1;
			    ans_s=T;
			}
			return ;
		}
//		return ;
	}
	if(x==16){
		return ;
	}
	dfs(x+1,T+"0");
	dfs(x+1,T+"1");
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
//		int flag=1;
//		for(int i=0;i<n;i++){
//			if(s[i]=='1'){
//				flag=0;
//			}
//		}
//		if(flag==1){
////			
//		}
//		else{
//            cout<<"begining:"<<'\n';
            ans_s="",ans_tot=0,zflag=0;
			dfs(1,"");
//			cout<<"ending:"<<'\n';
			if(zflag==1){
				cout<<ans_s<<'\n';
			}
			else{
				cout<<"Impossible"<<'\n';
			}
//		}
	}
//	cerr<<up<<'\n';
	return 0;
}
/*
0 1
4 20
1100

*/
