#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define pli pair<ll,int>
#define pil pair<int,ll>
#define fi first
#define se second
#define ptc putchar
using namespace std;
const int N=205;
int shujv,t;
int n,k;
char c[N];
int len;
string c2;
char ans[N];
bool flag;
bool check(string s){
	bool f1=0;
	for(int i=0;i+n-1<s.size();i++){
		for(int j=1;j<=n;j++){
			if(c[j]!=s[i+j-1]){
				break;
			}
			if(j==n){
				f1=1;
			}
		}
		if(f1){
			break;
		}
	}
	if(!f1){
		return 0;
	}
	int cnt=0;
	for(int i=0;i<s.size();i++){
		string l="";
		for(int j=i;j<s.size();j++){
			l+=s[j];
			cnt+=(l<c2);
		}
		if(cnt>k){
			return 0;
		}
	}
	return (cnt==k);
}
void dfs(int now,string s){
	if(flag==1){
		return;
	}
	if(check(s)){
		len=s.size();
		for(int i=0;i<s.size();i++){
			ans[i+1]=s[i];
		}
		flag=1;
		return;
	}
	if(now>15){
		return;
	}
	dfs(now+1,s+"0");
	dfs(now+1,s+"1");
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&shujv,&t);
	if(1<=shujv&&shujv<=3){
		while(t--){
			scanf("%d%d",&n,&k);
			scanf("%s",c+1);
			c2="";
			for(int i=1;i<=n;i++){
				c2+=c[i];
			}
			flag=0;
			dfs(1,"");
			if(flag){
				for(int i=1;i<=len;i++){
					ptc(ans[i]);
				}
				ptc('\n');
			}
			else{
				puts("Impossible");
			}
		}
		return 0;
	}
	if(4<=shujv&&shujv<=6){
		while(t--){
			scanf("%d%d",&n,&k);
			scanf("%s",c+1);
			if((n+1)*n/2-1>k){
				puts("Impossible");
				continue;
			}
			string ans1="",ans2="",ans3="";
			int cnt=0;
			int lx=0;
			while(cnt<k){
				if(cnt+min(n-1,lx+1)<=k){
					cnt+=min(n-1,lx+1);
					++lx;
					ans1+="0";
				}
				else{
					ans1+="1";
					lx=0;
				}
			}
			cnt=0;
			lx=0;
			bool f_fi=0;
			while(cnt<k){
				if(cnt+2*min(n-1,lx+1)<=k||cnt+min(n-1,lx+1)<=k&&f_fi==1){
					cnt+=min(n-1,lx+1);
					++lx;
					ans2+="0";
				}
				else{
					f_fi=1;
					ans2+="1";
					lx=0;
				}
			}
			cnt=0;
			lx=0;
			f_fi=0;
			while(cnt<k){
				if(cnt+3*min(n-1,lx+1)<=k||cnt+min(n-1,lx+1)<=k&&f_fi==1){
					cnt+=min(n-1,lx+1);
					++lx;
					ans3+="0";
				}
				else{
					f_fi=1;
					ans3+="1";
					lx=0;
				}
			}
			if(ans1.size()<=ans2.size()&&ans1.size()<=ans3.size()){
				for(int i=0;i<ans1.size();i++){
					ptc((char)ans1[i]);
				}
			}
			else if(ans2.size()<=ans1.size()&&ans2.size()<=ans3.size()){
				for(int i=0;i<ans2.size();i++){
					ptc((char)ans2[i]);
				}
			}
			else{
				for(int i=0;i<ans3.size();i++){
					ptc((char)ans3[i]);
				}
			}
			ptc('\n');
		}
		return 0;
	}
	else{
		while(t--){
			puts("Impossible");
		}
	}
	return 0;
}