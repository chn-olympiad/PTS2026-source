 #include<bits/stdc++.h>
using namespace std;
const int N=210;
int len,K;
char s[N];
int check(char *s1,int len1){
	for(int i=1;i<=min(len1,len);i++){
		if(s1[i]!=s[i])return s1[i]<s[i];
	}
	if(len==len1)return 2;
	if(len1<len)return 1;
	return 0;
}
namespace TestA{
	char now[N],p[N],ans[N],kong[N];
	bool dfs(int x,int top){
		if(x==top+1){
			bool flag=0;
			int tot=0;
			for(int i=1;i<=top;i++){
				for(int j=i;j<=top;j++){
					for(int k=i;k<=j;k++)
						p[k-i+1]=now[k];
					if(!flag&&j-i+1==len&&check(p,j-i+1)==2)flag=1;
					if(check(p,j-i+1)==1)tot++;
				}
			}
			if(!flag)return 0;
			if(tot==K){
				for(int i=1;i<=top;i++)ans[i]=now[i];
				return 1;
			}
			return 0;
		}
		now[x]='0';
		if(dfs(x+1,top))return 1;
		now[x]='1';
		if(dfs(x+1,top))return 1;
		return 0;
	}
	void work(){
		int n;
		cin>>n>>K;
		scanf("%s",s+1);
		len=strlen(s+1);
		for(int i=len;i<=15;i++){
			if(dfs(1,i)){
				for(int j=1;j<=i;j++)cout<<ans[j];
				cout<<endl;
				return ;
			}
		}
		cout<<"Impossible"<<endl;
		return ;
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		TestA::work();
	}
}