#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int ans[N],cnt,flag;
string t[N];
void dfs(int x,int nd,int k,string s){
	if(x==nd+1){
		string str;cnt=0;
		for(int i=1;i<=nd;i++)
			str+=ans[i]+'0';
		if(str.find(s)>=str.size()) return;
		for(int i=0;i<nd;i++){
			for(int j=i;j<nd;j++){
				string fstr="";
				for(int k=i;k<=j;k++){
					fstr+=str[k];
				}
				t[++cnt]=fstr;
			}
		}
		sort(t+1,t+cnt+1);
		if((k==1||t[k-1]<s)&&(k==cnt||s<=t[k+1])) flag=1,t[0]=str;
		return;
	}
	if(flag) return;
	ans[x]=0;dfs(x+1,nd,k,s);
	ans[x]=1;dfs(x+1,nd,k,s);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--){
		memset(t,0,sizeof(t));
		memset(ans,0,sizeof(ans));
		cnt=flag=0;
		int n,k;cin>>n>>k;
		string str;cin>>str;
		if(4<=c&&c<=6){
			if(n*(n+1)/2>k){cout<<"Impossible\n";continue;}
			int now=k,f=1;
			while(now){
				for(int i=1;now>=f*(f+1)/2;i++,f++)
					ans[++cnt]=0,f=min(f,n-1),now-=f;
				ans[++cnt]=1;f--;
			}
			for(int i=1;i<cnt;i++) cout<<ans[i];
			cout<<'\n';
		}else{
			for(int i=n+1;i<=15;i++){
				flag=0;dfs(1,i,k+1,str);
				if(flag) cout<<t[0];
				if(flag) break;
			}
			if(!flag) cout<<"Impossible";
			cout<<'\n';
		}
	}
	return 0;
}
