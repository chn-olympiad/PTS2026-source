#include<bits/stdc++.h>
using namespace std;
int cs,T,n,k;
string s,t,r;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d %d",&cs,&T);
	while(T--){
		scanf("%d %d",&n,&k);
		cin>>s;
		if(cs<=3){
			string ans="aaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
			for(int len=n;len<=15;len++){
				for(int mask=0;mask<(1<<len);mask++){
					int num=0,ok=0;t="";
					for(int i=1;i<=len;i++)t+=" ";
					for(int i=0;i<len;i++)t[i]='0'+(int)((mask>>i)&1);
					for(int i=0;i<len;i++){
						for(int j=i;j<len;j++){
							r=t.substr(i,j-i+1);
							if(r<s)num++;
							if(r==s)ok=1;
						}
					}
					if(ok&&num==k&&ans.size()>t.size())ans=t;
				}
			}
			if(ans.size()<=15)cout<<ans<<"\n";
			else cout<<"Impossible"<<"\n";
		}
	}
}