#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,flag,flag2;
string s,ans;
bool flag1(){
	for(int i=0;i<s.size();i++){
		if(s[i]==1)return 0;
	}return 1;
}
void dfs(int x,string v,int y){
	if(flag)return;
	if(x>y){
		int cnt=0;
		for(int i=0;i<v.size();i++)
			for(int j=i,k=0;j<v.size()&&j<=i+(int)(s.size())-1;j++,k++){
				if(v[j]>s[k])break;
				if(v[j]<s[k]){
					cnt+=v.size()-j;
					break;
				}
				if(k!=(int)(s.size())-1)cnt++;
			}
		if(cnt==k){
			flag=1;
			ans=v;
		}
		if(cnt<k)flag2=1;
		return;
	}
	dfs(x+1,'0'+v,y);
	dfs(x+1,'1'+v,y);
	dfs(x+1,v+'0',y);
	dfs(x+1,v+'1',y);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(s=="0"){
			cout<<"Impossible\n";
			continue;
		}
		if(n<=15&&k<=200){
			flag=0;
			ans="";
			int len=s.size();
			int x=len*(len+1)/2-1;
			for(int i=1;i<=15-len;i++){
				flag2=0;
				dfs(1,s,i);
				if(!flag2)break;
			}
			if(ans=="")cout<<"Impossible\n";
			else cout<<ans<<endl;
		}else if(flag1()){
			int len=s.size();
			int x=len*(len+1)/2-1;
			if(x>k){
				cout<<"Impossible\n";
				continue;
			}
			k-=x;
			for(int i=1;i<=1000;i++)ans+='0';
			while(k>=len-1){
				if(k<=x){
					int kk=k;
					int pp=-1;
					string hh="";
					while(kk>0){
						if(pp==-1){
							hh+="10";
							kk--;
							pp=2;
						}
						if(kk>=pp){
							kk-=pp;
							pp++;
							hh+='0';
						}else pp=-1;
					}
					string dd=s+hh;
					if(dd.size()<ans.size())ans=dd;
				}
				k-=len-1;
				s+="0";
			}
			int pp=-1;
			while(k>0){
				if(pp==-1){
					s+="10";
					k--;
					pp=2;
				}
				if(k>=pp){
					k-=pp;
					pp++;
					s+='0';
				}else pp=-1;
			}
			if(s.size()<ans.size())ans=s;
			cout<<ans<<endl;
		}else cout<<"Impossible\n";
	}
	return 0;
}
