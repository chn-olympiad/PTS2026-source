#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,k;
char s[210],mk[210],an[2010];
int ans=16;
int check(int m){
	if(m<n)return 0;
	int pd=0;
	for(int i=1;i<=m;i++){
		int ok=1;
		for(int j=i;j<=i+n-1;j++){
			if(mk[j]!=s[j-i+1]){
				ok=0;
				break;
			}
		}
		if(ok)pd=1;
	}
	if(!pd)return 0;
	string ss="";
	for(int i=1;i<=n;i++)ss+=s[i];
	int res=0;
	for(int i=1;i<=m;i++){
		string tt="";
		for(int j=i;j<=m;j++){
			tt+=mk[j];
//			if(m==1)cout<<tt<<endl;
			if(tt<ss)res++;
		}
	}
//	if(m==1)cout<<"------"<<' '<<mk[1]<<mk[2]<<' '<<res<<endl;
	if(res>k)return -1;
	return (res==k);
}
void dfs(int x){
	if(x>=ans)return;
	int g=check(x);
	if(g==-1)return;
	if(g==1){
		if(x<ans){
			ans=x;
			for(int i=1;i<=ans;i++)an[i]=mk[i];
		}
		return;
	}
	mk[x+1]='0';
	dfs(x+1);
	mk[x+1]='1';
	dfs(x+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		cin>>(s+1);
		if((C>=4&&C<=6)){
			int j=0;
			int pd=0;
			for(j=n;;j++){
				int res=0;
				for(int i=1;i<n;i++){
					res+=j-i+1;
				}
//				cout<<j<<' '<<res<<endl;
				if(res>k)break;
				if(res==k){
					pd=1;
					break;
				}
				if(j>10000&&res==0)break;
			}
			
			if(pd==1){
				for(int i=1;i<=j;i++){
					cout<<'0';
				}
				cout<<endl;
			}else{
				j--;
				if(j>=10000){
					cout<<"Impossible"<<endl;
					continue;
				}
				int res=0;
				for(int i=1;i<=j;i++)an[i]='0';
				for(int i=1;i<n;i++){
					res+=j-i+1;
				}
//				cout<<res<<endl;
				int tot=0;
				while(res<k){
//					cout<<tot<<endl;
					tot++;
					if(tot>1000)break;
					an[++j]='1';
					for(int z=n;z>=1;z--){
						int rrr=0;
						for(int i=1;i<n;i++){
							if(z>i)rrr+=z-i+1;
						}
//						cout<<z<<' '<<rrr<<endl;
						if(res+rrr<=k){
							for(int i=1;i<=rrr;i++)an[++j]='0';
							res+=rrr;
//							cout<<res<<endl;
							break;
						}
					}
					
				}
				if(res!=k)cout<<"Impossible"<<endl;
				else{
//					cout<<an[336]<<' '<<j<<endl;
					for(int i=1;i<=j;i++){
						cout<<an[i];
					}
					cout<<endl;
				}
			}
			continue;
		}
		if(C==0||(C>=1&&C<=3)){
			ans=16;
			dfs(0);
			if(ans<=15)for(int i=1;i<=ans;i++)cout<<an[i];
			else cout<<"Impossible";
			cout<<endl;
			continue;
		}
	}
	
	
	return 0;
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


0 5
1 200
0
1 200
0
1 200
0
1 200
0
1 200
0

*/